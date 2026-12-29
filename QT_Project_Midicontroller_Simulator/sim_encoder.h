#ifndef SIM_ENCODER_H
#define SIM_ENCODER_H

#include <cstdint>
#include <memory>
#include <optional>
#include <string>

#include "configuration.h"
#include "midimessage.h"
#include "sim_button.h"

namespace Simulation
{
class Sim_Encoder
{
private:
    uint16_t id;
    std::string name;

    // MIDI-instellingen, leeg als ze niet ingesteld zijn
    std::optional<uint8_t> channel;
    std::optional<uint8_t> ccNumber;

    // MIDI CC-bereik en huidige waarde (0 tot 127)
    // Vereiste 37: 2 useful unsigned chars or other better usage of memory efficient type
    // MIDI-waarden liggen tussen 0 en 127 en passen in 1 byte. Drie uint8_t gebruiken samen 3 bytes, drie int's 12 bytes.
    // Er zijn tot 64 encoders, en op een echte microcontroller is het geheugen beperkt.
    uint8_t minValue;
    uint8_t maxValue;
    // Vereiste 31: useful member variabel
    // value onthoudt de huidige stand van de encoder. Een draai geeft enkel het aantal stappen door,
    // dus zonder deze variabele is de nieuwe CC-waarde niet te berekenen. Zo houdt elke bank ook zijn eigen standen bij.
    uint8_t value;

    // Leeg als de encoder geen eigen kleur heeft
    std::optional<Configuration::Color> ledColor;

    // De drukknop in de encoder, nullptr als hij niet actief is
    std::unique_ptr<Sim_Button> button;

    // Vereiste 35: useful friend function or class
    // reset() is private: alleen de bank mag een encoder resetten, want daarna moeten ook het MIDI-bericht en de leds volgen.
    // Een widget kan reset() dus niet per ongeluk rechtstreeks oproepen. Zonder deze friend compileert Sim_Bank::resetEncoder() niet.
    friend class Sim_Bank;

    // Zet de laagste waarde, geeft true als de waarde veranderd is
    bool reset();

public:
    // Constructor
    explicit Sim_Encoder(const Configuration::EncoderConfig& configuration);

    // Copy constructor, kopieert ook de knop
    Sim_Encoder(const Sim_Encoder& other);

    // Getters
    uint16_t getID() const;
    // Vereiste 39: at least 4 useful const references for functions
    // De functie geeft de naam terug zonder de string te kopiëren. De naam wordt bij elk MIDI-bericht opgevraagd.
    // Door const kan de ontvanger de naam van de encoder niet wijzigen.
    const std::string& getName() const;

    // Vereiste 32: useful getters and setters for member variables
    // De waarde is private en alleen te lezen via deze getter. Aanpassen kan enkel met rotate() en reset(),
    // die het minimum en maximum bewaken. Daarom is er bewust geen setter.
    uint8_t getValue() const;
    const std::optional<Configuration::Color>& getLedColor() const;
    Sim_Button* getButton();

    // Hoeveel leds de huidige waarde tonen
    uint8_t getLitLedCount(uint8_t ledCount) const;

    // Bediening van de encoder
    // Geeft true als de waarde veranderd is
    bool rotate(int steps);

    std::optional<Midi::MidiMessage> createMessage() const;
};
} // namespace Simulation

#endif // SIM_ENCODER_H
