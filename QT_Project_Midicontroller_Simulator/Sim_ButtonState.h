#ifndef SIM_BUTTONSTATE_H
#define SIM_BUTTONSTATE_H

#include <cstdint>

namespace Simulation
{
enum class Sim_ButtonState : uint8_t
{
    RELEASED = 0,
    PRESSED
};
} // namespace Simulation

#endif