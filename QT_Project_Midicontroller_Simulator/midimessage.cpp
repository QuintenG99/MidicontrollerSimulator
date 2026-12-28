#include "midimessage.h"
#include <stdexcept>

//Default constructor
MidiMessage::MidiMessage()
    : MidiMessage(MidiMessageType::ControlChange, 1,0,0)
{
}

//Constructor with all message data
MidiMessage::MidiMessage(MidiMessageType type, uint8_t channel, uint8_t number, uint8_t value)
    : type(type),
    channel(channel),
    number(number),
    value(value)

{
    if (channel < 1 || channel > 16)
    {
        throw std::invalid_argument("Midi channel must be between 1 and 16");
    }
    if (number >127 || value > 127)
    {
        throw std::invalid_argument("Midi number and value must be between 0 and 127");
    }
}

//Getters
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
