#ifndef BUTTONFUNCTION_H
#define BUTTONFUNCTION_H

#include <cstdint>

namespace Configuration
{
enum class ButtonFunction : uint8_t
{
    NOTE = 0,
    ENCODER_RESET,
    BANK_RESET,
    BANK_CHANGE
};
} // namespace Configuration

#endif // BUTTONFUNCTION_H