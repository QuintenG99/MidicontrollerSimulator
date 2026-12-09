#ifndef BUTTONMODE_H
#define BUTTONMODE_H

#include <cstdint>

enum class ButtonMode : uint8_t
{
    MOMENTARY = 0,
    ON_OFF
};

#endif // BUTTONMODE_H