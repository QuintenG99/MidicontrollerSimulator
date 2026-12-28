#include "sim_encoder.h"

#include <algorithm>

// Constructor
Sim_Encoder::Sim_Encoder(const EncoderConfig& configuration)
    : id(configuration.id),
    name(configuration.name),
    channel(configuration.midiChannel),
    ccNumber(configuration.midiNote),
    minValue(configuration.minMidiCCValue),
    maxValue(configuration.maxMidiCCValue),
    value(configuration.minMidiCCValue)
{
}

// Getters
uint16_t Sim_Encoder::getID() const
{
    return id;
}

const std::string& Sim_Encoder::getName() const
{
    return name;
}

uint8_t Sim_Encoder::getValue() const
{
    return value;
}

// Encoder control
bool Sim_Encoder::rotate(int steps)
{
    int newValue = std::clamp<int>(value + steps, minValue, maxValue);

    if (newValue == value)
    {
        return false;
    }

    value = static_cast<uint8_t>(newValue);
    return true;
}

std::optional<MidiMessage> Sim_Encoder::createMessage() const
{
    if(!channel.has_value() || !ccNumber.has_value())
    {
        return std::nullopt;
    }

    return MidiMessage(MidiMessageType::ControlChange, *channel, *ccNumber, value);
}
