#ifndef SIM_BUTTON_H
#define SIM_BUTTON_H

#include <array>
#include <cstdint>
#include <optional>
#include <string>

#include "configuration.h"
#include "midimessage.h"
#include "Sim_ButtonState.h"

namespace Simulation
{
// Vereiste 3: useful and correct encapsulation (explain why)
// De interne toestand van de knop wordt beschermd en uitsluitend via publieke functies aangepast.
// Zo blijft Sim_Button zelf verantwoordelijk voor de toestand van de knop.
// Andere onderdelen kunnen de toestand opvragen of wijzigen via de voorziene functies,
// zonder rechtstreeks toegang te krijgen tot de interne gegevens.
class Sim_Button
{
private:
    uint16_t id;
    std::string name;
    Sim_ButtonState state;

    // MIDI-instellingen
    bool active;
    uint8_t channel;
    std::optional<uint8_t> note;
    Configuration::ButtonFunction function;
    Configuration::ButtonMode mode;

    // Bankinstellingen
    std::optional<uint8_t> targetBank;
    bool resetCurrentBank;
    bool resetAllBanks;
    std::array<bool, 8> resetBanks;

    // True zolang de noot speelt
    bool noteOn;

    bool sendsNotes() const;
    Midi::MidiMessage createMessage() const;

public:
    // Constructor
    explicit Sim_Button(const Configuration::ButtonConfig& configuration);

    // Getters
    uint16_t getID() const;
    const std::string& getName() const;
    Configuration::ButtonMode getMode() const;
    Configuration::ButtonFunction getFunction() const;
    std::optional<uint8_t> getTargetBank() const;
    bool isActive() const;

    // True als deze Bank Reset-knop de gegeven bank moet resetten
    bool resetsBank(uint8_t bankNumber, uint8_t currentBankNumber) const;

    Sim_ButtonState getState() const;
    bool isPressed() const;
    bool isNoteOn() const;

    // Beheer van de toestand
    bool setState(Sim_ButtonState state);

    // Beide geven het te versturen bericht terug, of niets
    std::optional<Midi::MidiMessage> press();
    std::optional<Midi::MidiMessage> release();

    // Stopt een noot die nog speelt
    std::optional<Midi::MidiMessage> stopNote();
};
} // namespace Simulation

#endif // SIM_BUTTON_H