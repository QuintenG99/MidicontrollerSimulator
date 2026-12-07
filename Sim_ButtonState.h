#ifndef SIM_BUTTONSTATE_H
#define SIM_BUTTONSTATE_H

#include <cstdint>

enum class Sim_ButtonState : uint8_t
{
    RELEASED = 0,
    PRESSED
};

#endif