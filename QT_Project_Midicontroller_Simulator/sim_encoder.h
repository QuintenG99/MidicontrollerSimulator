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

    //MIDI settings, empty when not configured
    std::optional<uint8_t> channel;
    std::optional<uint8_t> ccNumber;

    // MIDI CC range and current value (0 to 127)
    // Vereiste 37: 2 useful unsigned chars or other better usage of memory efficient type
    // MIDI-waarden liggen tussen 0 en 127 en passen in 1 byte. Drie uint8_t gebruiken samen 3 bytes, drie int's 12 bytes.
    // Er zijn tot 64 encoders, en op een echte microcontroller is het geheugen beperkt.
    uint8_t minValue;
    uint8_t maxValue;
    // Vereiste 31: useful member variabel
    // value onthoudt de huidige stand van de encoder. Een draai geeft enkel het aantal stappen door,
    // dus zonder deze variabele is de nieuwe CC-waarde niet te berekenen. Zo houdt elke bank ook zijn eigen standen bij.
    uint8_t value;

    // Empty when the encoder has no color of its own
    std::optional<Configuration::Color> ledColor;

    // The push button inside the encoder, nullptr when it is not active
    std::unique_ptr<Sim_Button> button;

    // Vereiste 35: useful friend function or class
    // reset() is private: alleen de bank mag een encoder resetten, want daarna moeten ook het MIDI-bericht en de leds volgen.
    // Een widget kan reset() dus niet per ongeluk rechtstreeks oproepen. Zonder deze friend compileert Sim_Bank::resetEncoder() niet.
    friend class Sim_Bank;

    // Set the lowest value, returns true when the value has changed
    bool reset();

public:
    // Constructor
    explicit Sim_Encoder(const Configuration::EncoderConfig& configuration);

    // Copy constructor, also copies the button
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

    // How many of the LEDs show the current value
    uint8_t getLitLedCount(uint8_t ledCount) const;

    // Encoder control
    // Returns true when the value has changed
    bool rotate(int steps);

    std::optional<Midi::MidiMessage> createMessage() const;
};
} // namespace Simulation

#endif // SIM_ENCODER_H
