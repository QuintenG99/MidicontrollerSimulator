#ifndef SIM_ELEMENTTYPE_H
#define SIM_ELEMENTTYPE_H

#include <cstdint>

namespace Simulation
{
enum class Sim_ElementType : uint8_t
{
    ENCODER = 0,
    BUTTON,
    LEDRING,
    LCD
};
} // namespace Simulation

#endif