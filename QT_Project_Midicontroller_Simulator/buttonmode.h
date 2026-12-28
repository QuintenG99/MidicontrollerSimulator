#ifndef BUTTONMODE_H
#define BUTTONMODE_H

#include <cstdint>

namespace Configuration
{
enum class ButtonMode : uint8_t
{
    MOMENTARY = 0,
    ON_OFF
};
} // namespace Configuration

#endif // BUTTONMODE_H