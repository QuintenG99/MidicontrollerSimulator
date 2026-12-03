#ifndef OBJECTCONFIG_H
#define OBJECTCONFIG_H

#include <cstdint>
#include <string>

struct ObjectConfig
{
    uint16_t id = 0;          // Volledig ID (ElementType + objectnummer).
    std::string name = "";    // Persoonlijke naam van het object.

    uint8_t midiCC = 0;       // MIDI CC-waarde.
    uint8_t midiNote = 0;     // MIDI Note-nummer.
};

#endif // OBJECTCONFIG_H
