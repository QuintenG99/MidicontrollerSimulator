#include "sim_ledmanager.h"

#include <stdexcept>

namespace Simulation
{
using namespace Configuration;

// Constructor
Sim_LedManager::Sim_LedManager(uint8_t ledRingNumber)
    : ledRingNumber(ledRingNumber)
{
    if (ledRingNumber < 1 || ledRingNumber > 8)
    {
        throw std::out_of_range("Invalid LED ring number");
    }

    // Geef de 12 leds een globaal ID
    uint16_t firstLedID = (ledRingNumber - 1) * LED_COUNT + 1;

    for (uint8_t i = 0; i < LED_COUNT; i++)
    {
        leds[i] = Sim_Led(firstLedID + i);
    }
}

// Getters
uint8_t Sim_LedManager::getLedRingNumber() const
{
    return ledRingNumber;
}

uint8_t Sim_LedManager::getLedCount() const
{
    return LED_COUNT;
}

Sim_Led* Sim_LedManager::getLed(uint8_t ledNumber)
{
    if (ledNumber < 1 || ledNumber > LED_COUNT)
    {
        return nullptr;
    }

    return &leds[ledNumber - 1];
}

const Sim_Led* Sim_LedManager::getLed(uint8_t ledNumber) const
{
    if (ledNumber < 1 || ledNumber > LED_COUNT)
    {
        return nullptr;
    }

    return &leds[ledNumber - 1];
}

// Bediening van de leds
void Sim_LedManager::turnOnAll()
{
    for (Sim_Led& led : leds)
    {
        led.turnOn();
    }
}

void Sim_LedManager::turnOffAll()
{
    for (Sim_Led& led : leds)
    {
        led.turnOff();
    }
}

void Sim_LedManager::setAllColor(const Color& color)
{
    for (Sim_Led& led : leds)
    {
        led.setColor(color);
    }
}
} // namespace Simulation
