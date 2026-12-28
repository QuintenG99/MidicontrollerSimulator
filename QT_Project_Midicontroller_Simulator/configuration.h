// Vereiste 13: correct protections (for header files)
// Deze include guard zorgt dat de inhoud maar één keer gelezen wordt. configuration.h komt via verschillende headers binnen
// (bijvoorbeeld sim_encoder.h en sim_button.h). Zonder guard zou EncoderConfig dan twee keer gedefinieerd worden en compileert het niet.
// Elke header in dit project heeft zo'n guard.
#ifndef CONFIGURATION_H
#define CONFIGURATION_H

#include <cstdint>
#include <optional>
#include <string>
#include <array>

#include "color.h"
#include "buttonfunction.h"
#include "buttonmode.h"

namespace Configuration
{
// ============================================================
// ENCODER BUTTON CONFIGURATION
// ============================================================

struct EncoderButtonConfig
{
    uint16_t id = 0;

    bool active = false;

    std::string name = "";

    std::optional<uint8_t> midiNote = std::nullopt;

    ButtonFunction function = ButtonFunction::ENCODER_RESET;
    ButtonMode mode = ButtonMode::MOMENTARY;
};


// ============================================================
// ENCODER CONFIGURATION
// ============================================================

struct EncoderConfig
{
    uint16_t id = 0;

    std::string name = "";

    std::optional<uint8_t> midiChannel = 1;
    std::optional<uint8_t> midiNote = std::nullopt;

    uint8_t minMidiCCValue = 0;
    uint8_t maxMidiCCValue = 127;

    std::optional<Color> ledColor = std::nullopt;

    EncoderButtonConfig button;
};


// ============================================================
// BANK CONFIGURATION
// ============================================================

struct BankConfig
{
    uint16_t id = 0;

    std::string name = "";

    std::array<bool, 8> activeEncoders{};

    std::optional<Color> ledColor = std::nullopt;

    std::array<EncoderConfig, 8> encoders{};
};


// ============================================================
// BUTTON CONFIGURATION
// ============================================================

struct ButtonConfig
{
    uint16_t id = 0;

    std::string name = "";

    bool active = false;

    uint8_t midiChannel = 1;
    std::optional<uint8_t> midiNote = std::nullopt;

    ButtonFunction function = ButtonFunction::NOTE;
    ButtonMode mode = ButtonMode::MOMENTARY;

    std::optional<uint8_t> targetBank = std::nullopt;

    bool resetCurrentBank = false;
    bool resetAllBanks = false;

    std::array<bool, 8> resetBanks{};
};
} // namespace Configuration

#endif // CONFIGURATION_H