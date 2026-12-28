#pragma once
#include <cstdint>

namespace Configuration
{
enum class ElementType : uint8_t
{
    LCD     = 0b000,
    LEDRING = 0b001,
    BANK    = 0b010,
    ENCODER = 0b011,
    BUTTON  = 0b100
};
} // namespace Configuration
