#include "sim_button.h"

namespace Simulation
{
using namespace Configuration;
using namespace Midi;

// Constructor
Sim_Button::Sim_Button(const ButtonConfig& configuration)
    : id(configuration.id),
    name(configuration.name),
    state(Sim_ButtonState::RELEASED),
    active(configuration.active),
    channel(configuration.midiChannel),
    note(configuration.midiNote),
    function(configuration.function),
    mode(configuration.mode),
    targetBank(configuration.targetBank),
    resetCurrentBank(configuration.resetCurrentBank),
    resetAllBanks(configuration.resetAllBanks),
    resetBanks(configuration.resetBanks),
    noteOn(false)
{
}

// Getters
uint16_t Sim_Button::getID() const
{
    return id;
}

const std::string& Sim_Button::getName() const
{
    return name;
}

ButtonMode Sim_Button::getMode() const
{
    return mode;
}

ButtonFunction Sim_Button::getFunction() const
{
    return function;
}

std::optional<uint8_t> Sim_Button::getTargetBank() const
{
    return targetBank;
}

bool Sim_Button::isActive() const
{
    return active;
}

bool Sim_Button::resetsBank(uint8_t bankNumber, uint8_t currentBankNumber) const
{
    if (resetAllBanks)
    {
        return true;
    }

    if (resetCurrentBank)
    {
        return bankNumber == currentBankNumber;
    }

    return bankNumber >= 1 &&
           bankNumber <= resetBanks.size() &&
           resetBanks[bankNumber - 1];
}

Sim_ButtonState Sim_Button::getState() const
{
    return state;
}

bool Sim_Button::isPressed() const
{
    return state == Sim_ButtonState::PRESSED;
}

bool Sim_Button::isNoteOn() const
{
    return noteOn;
}

// Beheer van de toestand
bool Sim_Button::setState(Sim_ButtonState state)
{
    // Vereiste 28: useful usage of "this" (if the code does not work without it)
    // De parameter en de member variable heten allebei state. Zonder this-> wordt de parameter met zichzelf vergeleken:
    // dat is altijd gelijk, dus de functie zou altijd false geven en de knop zou nooit ingedrukt raken.
    if (this->state == state)
    {
        return false;
    }

    this->state = state;
    return true;
}

std::optional<MidiMessage> Sim_Button::press()
{
    if (!setState(Sim_ButtonState::PRESSED) || !sendsNotes())
    {
        return std::nullopt;
    }

    // Een On/Off-knop wisselt bij elke druk, een Momentary-knop gaat altijd aan.
    noteOn = (mode == ButtonMode::ON_OFF) ? !noteOn : true;

    return createMessage();
}

std::optional<MidiMessage> Sim_Button::release()
{
    if (!setState(Sim_ButtonState::RELEASED) || !sendsNotes())
    {
        return std::nullopt;
    }

    // Een On/Off-knop houdt zijn noot aan tot de volgende druk.
    if (mode == ButtonMode::ON_OFF)
    {
        return std::nullopt;
    }

    noteOn = false;

    return createMessage();
}

std::optional<MidiMessage> Sim_Button::stopNote()
{
    if (!noteOn)
    {
        return std::nullopt;
    }

    noteOn = false;

    return createMessage();
}

// MIDI
bool Sim_Button::sendsNotes() const
{
    // Een Bank Change- of Bank Reset-knop met een noot stuurt ook die noot.
    return active && note.has_value();
}

MidiMessage Sim_Button::createMessage() const
{
    if (noteOn)
    {
        return MidiMessage(MidiMessageType::NoteOn, channel, *note, 127);
    }

    return MidiMessage(MidiMessageType::NoteOff, channel, *note, 0);
}
} // namespace Simulation
