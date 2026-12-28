#include "sim_encoder.h"

#include <algorithm>

// Constructor
// Vereiste 22: at least 2 parameterized constructors
// De encoder krijgt zijn volledige configuratie mee, zodat hij meteen zijn naam, MIDI-kanaal, CC-nummer en bereik kent
// en start op zijn minimumwaarde. Een encoder zonder instellingen kan zo niet bestaan.
Sim_Encoder::Sim_Encoder(const EncoderConfig& configuration)
    : id(configuration.id),
    name(configuration.name),
    channel(configuration.midiChannel),
    ccNumber(configuration.midiNote),
    minValue(configuration.minMidiCCValue),
    maxValue(configuration.maxMidiCCValue),
    value(configuration.minMidiCCValue),
    ledColor(configuration.ledColor)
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

const std::optional<Color>& Sim_Encoder::getLedColor() const
{
    return ledColor;
}

uint8_t Sim_Encoder::getLitLedCount(uint8_t ledCount) const
{
    const int range = maxValue - minValue;

    if (range <= 0)
    {
        return 0;
    }

    // Adding half the range rounds to the nearest LED.
    return static_cast<uint8_t>(((value - minValue) * ledCount + range / 2) / range);
}

// Encoder control
// Vereiste 29: useful member function
// rotate() past de waarde aan en houdt ze tussen het ingestelde minimum en maximum.
// Het resultaat vertelt of de waarde veranderd is, zodat er op het maximum geen dubbele MIDI-berichten vertrekken.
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

bool Sim_Encoder::reset()
{
    if (value == minValue)
    {
        return false;
    }

    value = minValue;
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
