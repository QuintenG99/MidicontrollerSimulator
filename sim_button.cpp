#include "sim_button.h"

// Constructor
Sim_Button::Sim_Button(uint16_t id)
    : id(id),
    state(Sim_ButtonState::RELEASED)
{
}

// Getters
uint16_t Sim_Button::getID() const
{
    return id;
}

Sim_ButtonState Sim_Button::getState() const
{
    return state;
}

bool Sim_Button::isPressed() const
{
    return state == Sim_ButtonState::PRESSED;
}

// State management
bool Sim_Button::setState(Sim_ButtonState state)
{
    if (this->state == state)
    {
        return false;
    }

    this->state = state;
    return true;
}

void Sim_Button::press()
{
    setState(Sim_ButtonState::PRESSED);
}

void Sim_Button::release()
{
    setState(Sim_ButtonState::RELEASED);
}