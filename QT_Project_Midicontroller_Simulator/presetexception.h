#ifndef PRESETEXCEPTION_H
#define PRESETEXCEPTION_H

#include <stdexcept>

namespace Presets
{
// Thrown when a preset cannot be read. what() tells the user why.
class PresetException : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};
} // namespace Presets

#endif // PRESETEXCEPTION_H
