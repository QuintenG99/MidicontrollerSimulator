#include "sim_encoder.h"

#include <algorithm>

namespace Simulation
{
using namespace Configuration;
using namespace Midi;

namespace
{
// De knop van een encoder werkt als een algemene knop op het kanaal van de encoder
ButtonConfig toButtonConfig(const EncoderConfig& encoder)
{
    ButtonConfig button;

    button.id = encoder.button.id;
    button.name = encoder.button.name;
    button.active = encoder.button.active;
    button.midiChannel = encoder.midiChannel.value_or(1);
    button.midiNote = encoder.button.midiNote;
    button.function = encoder.button.function;
    button.mode = encoder.button.mode;

    return button;
}
}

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
    if (configuration.button.active)
    {
        button = std::make_unique<Sim_Button>(toButtonConfig(configuration));
    }
}

// Vereiste 23: at least 2 copy constructors
// button is een unique_ptr en kan niet zomaar gekopieerd worden, dus C++ maakt hier zelf geen copy constructor.
// Deze maakt een nieuwe Sim_Button met dezelfde toestand. De kopie en het origineel delen zo niets en kunnen los van elkaar verdwijnen.
Sim_Encoder::Sim_Encoder(const Sim_Encoder& other)
    : id(other.id),
    name(other.name),
    channel(other.channel),
    ccNumber(other.ccNumber),
    minValue(other.minValue),
    maxValue(other.maxValue),
    value(other.value),
    ledColor(other.ledColor)
{
    if (other.button != nullptr)
    {
        button = std::make_unique<Sim_Button>(*other.button);
    }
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

Sim_Button* Sim_Encoder::getButton()
{
    return button.get();
}

uint8_t Sim_Encoder::getLitLedCount(uint8_t ledCount) const
{
    const int range = maxValue - minValue;

    if (range <= 0)
    {
        return 0;
    }

    // Door de helft van het bereik op te tellen wordt afgerond naar de dichtstbijzijnde led.
    return static_cast<uint8_t>(((value - minValue) * ledCount + range / 2) / range);
}

// Bediening van de encoder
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
} // namespace Simulation
