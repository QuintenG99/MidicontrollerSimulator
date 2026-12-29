#include "sim_led.h"

namespace Simulation
{
using namespace Configuration;

// Default constructor
// Vereiste 21: at least 2 default constructors
// Sim_LedManager bewaart zijn 12 leds in een std::array<Sim_Led, 12>. Die array maakt eerst 12 leds zonder argumenten aan,
// en dat kan alleen met deze default constructor. Elke led start uit. Daarna krijgt elke led zijn echte ID.
Sim_Led::Sim_Led()
    : id(0),
    active(false),
    color{0, 0, 0}
{
}

// Constructor met ID
Sim_Led::Sim_Led(uint16_t id)
    : id(id),
    active(false),
    color{0, 0, 0}
{
}

// Getters
uint16_t Sim_Led::getID() const
{
    return id;
}

bool Sim_Led::isActive() const
{
    return active;
}

Color Sim_Led::getColor() const
{
    return color;
}

// Setters
void Sim_Led::setActive(bool active)
{
    this->active = active;
}

void Sim_Led::setColor(const Color& color)
{
    this->color = color;
}

// Bediening van de leds
void Sim_Led::turnOn()
{
    active = true;
}

void Sim_Led::turnOff()
{
    active = false;
}
} // namespace Simulation
