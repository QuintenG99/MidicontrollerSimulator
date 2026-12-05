#ifndef OBJECTCONFIG_H
#define OBJECTCONFIG_H

#include <cstdint>
#include <string>
#include <optional>

#include "buttonfunction.h"
#include "buttonmode.h"
#include "color.h"

struct ObjectConfig
{
    uint16_t id = 0;                                    // Volledig ID van het object.
    std::optional<std::string> name = std::nullopt;     // Naam van het object.

    std::optional<uint8_t> midiNote = std::nullopt;     // MIDI Note-nummer.
    std::optional<uint8_t> midiChannel = std::nullopt;  // MIDI-kanaal.

    uint8_t minMidiCCValue = 0;                         // Minimale MIDI CC-waarde (encoders).
    uint8_t maxMidiCCValue = 0;                         // Maximale MIDI CC-waarde (encoders).

    std::optional<ButtonFunction> buttonFunction = std::nullopt;
    std::optional<ButtonMode> buttonMode = std::nullopt;

    std::optional<uint8_t> targetEncoder = std::nullopt;
    std::optional<uint8_t> targetBank = std::nullopt;

      std::optional<Color> color = std::nullopt;
};

#endif // OBJECTCONFIG_H