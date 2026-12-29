#ifndef MIDILIMITS_H
#define MIDILIMITS_H

#include <cstdint>

namespace Midi
{
// Vereiste 33: correct usage of inline function
// Deze controles staan in een header die config.cpp, preset.cpp en midimessage.cpp gebruiken. Zonder inline zou elk van die
// bestanden een eigen definitie bevatten en stopt de linker met "multiple definition". De MIDI-grenzen staan zo op één plaats.
inline bool isValidMidiChannel(uint8_t channel)
{
    return channel >= 1 && channel <= 16;
}

// Voor noten, CC-nummers en waarden
inline bool isValidMidiValue(uint8_t value)
{
    return value <= 127;
}
} // namespace Midi

#endif // MIDILIMITS_H
