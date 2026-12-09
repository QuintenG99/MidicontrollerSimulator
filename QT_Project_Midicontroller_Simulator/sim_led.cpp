#include "sim_led.h"

// Default constructor
Sim_Led::Sim_Led()
    : id(0),
    active(false),
    color{0, 0, 0}
{
}

// Constructor with ID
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

// LED control
void Sim_Led::turnOn()
{
    active = true;
}

void Sim_Led::turnOff()
{
    active = false;
}