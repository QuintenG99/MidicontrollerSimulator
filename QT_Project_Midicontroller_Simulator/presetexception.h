#ifndef PRESETEXCEPTION_H
#define PRESETEXCEPTION_H

#include <stdexcept>

namespace Presets
{
// Wordt gegooid als een preset niet gelezen kan worden. what() vertelt de gebruiker waarom.
class PresetException : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};
} // namespace Presets

#endif // PRESETEXCEPTION_H
