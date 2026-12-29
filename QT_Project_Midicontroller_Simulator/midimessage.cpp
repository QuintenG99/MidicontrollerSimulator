#include "midimessage.h"
#include "midilimits.h"
#include <stdexcept>

namespace Midi
{
// Default constructor
// Vereiste 21: at least 2 default constructors
// MidiSender::processQueue() maakt eerst een leeg MidiEvent (met een MidiMessage erin) en laat dat daarna invullen door de wachtrij.
// Dat lege bericht kan alleen bestaan dankzij deze default constructor.
MidiMessage::MidiMessage()
    // Vereiste 26: constructor forwarding
    // De default constructor stuurt zijn startwaarden door naar de constructor hieronder.
    // Zo staat de controle op geldige MIDI-waarden maar op één plaats en geldt ze ook voor een leeg bericht.
    : MidiMessage(MidiMessageType::ControlChange, 1,0,0)
{
}

// Constructor met alle gegevens van het bericht
// Vereiste 22: at least 2 parameterized constructors
// Een MIDI-bericht krijgt zijn soort, kanaal, nummer en waarde meteen bij het aanmaken.
// Er zijn geen setters, dus na deze controle kan een bericht nooit meer ongeldig worden.
MidiMessage::MidiMessage(MidiMessageType type, uint8_t channel, uint8_t number, uint8_t value)
    : type(type),
    channel(channel),
    number(number),
    value(value)

{
    if (!isValidMidiChannel(channel))
    {
        throw std::invalid_argument("Midi channel must be between 1 and 16");
    }
    if (!isValidMidiValue(number) || !isValidMidiValue(value))
    {
        throw std::invalid_argument("Midi number and value must be between 0 and 127");
    }
}

// Getters
MidiMessageType MidiMessage::getType() const
{
    return type;
}

uint8_t MidiMessage::getChannel() const
{
    return channel;
}

uint8_t MidiMessage::getNumber() const
{
    return number;
}

uint8_t MidiMessage::getValue() const
{
    return value;
}
} // namespace Midi
