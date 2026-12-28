#include "sim_encoder.h"

#include <algorithm>

// Constructor
Sim_Encoder::Sim_Encoder(uint16_t id, uint8_t minValue, uint8_t maxValue)
    : id(id),
    minValue(minValue),
    maxValue(maxValue),
    value(minValue)
{
}

// Getters
uint16_t Sim_Encoder::getID() const
{
    return id;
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
