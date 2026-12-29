#ifndef CONFIG_H
#define CONFIG_H

#include <array>
#include <cstdint>
#include <optional>
#include <string>

#include "configuration.h"
#include "idmanager.h"

namespace Configuration
{
// Vereiste 2: useful and correct abstraction (explain why)
// Config bundelt alle instellingen van de MIDI-controller op één centrale plaats.
// Hierdoor hoeven andere onderdelen de configuratie niet afzonderlijk bij te houden en kunnen ze via Config dezelfde instellingen raadplegen of aanpassen.
class Config
{
private:

    // ========================================================
    // OPSLAG VAN DE CONFIGURATIE
    // ========================================================

    uint8_t bankCount = 0;

    std::array<BankConfig, 8> banks{};
    std::array<ButtonConfig, 9> buttons{};

    // ========================================================
    // INTERNE TOEGANG
    // ========================================================

    BankConfig* getMutableBank(uint8_t bankNumber);

    EncoderConfig* getMutableEncoder(uint8_t bankNumber,
                                     uint8_t position);

    EncoderButtonConfig* getMutableEncoderButton(uint8_t bankNumber,
                                                 uint8_t position);

    ButtonConfig* getMutableButton(uint8_t buttonNumber);

public:

    // ========================================================
    // CONSTRUCTOR
    // ========================================================

    explicit Config(const IDManager& idManager);

    // ========================================================
    // AANTAL BANKEN
    // ========================================================

    bool setBankCount(uint8_t count);
    uint8_t getBankCount() const;

    // ========================================================
    // TOEGANG TOT DE BANKEN
    // ========================================================

    const BankConfig* getBank(uint8_t bankNumber) const;

    bool setBankName(uint8_t bankNumber,
                     const std::string& name);

    bool setBankLedColor(uint8_t bankNumber,
                         std::optional<Color> color);

    // ========================================================
    // TOEGANG TOT DE ENCODERS
    // ========================================================

    const EncoderConfig* getEncoder(uint8_t bankNumber,
                                    uint8_t position) const;

    bool setEncoderActive(uint8_t bankNumber,
                          uint8_t position,
                          bool active);

    bool isEncoderActive(uint8_t bankNumber,
                         uint8_t position) const;

    bool setEncoderName(uint8_t bankNumber,
                        uint8_t position,
                        const std::string& name);

    bool setEncoderMidiChannel(uint8_t bankNumber,
                               uint8_t position,
                               std::optional<uint8_t> channel);

    bool setEncoderMidiNote(uint8_t bankNumber,
                            uint8_t position,
                            std::optional<uint8_t> note);

    bool setEncoderMidiCCRange(uint8_t bankNumber,
                               uint8_t position,
                               uint8_t minValue,
                               uint8_t maxValue);

    bool setEncoderLedColor(uint8_t bankNumber,
                            uint8_t position,
                            std::optional<Color> color);

    // ========================================================
    // TOEGANG TOT DE ENCODERKNOP
    // ========================================================

    const EncoderButtonConfig* getEncoderButton(uint8_t bankNumber,
                                                uint8_t position) const;

    bool setEncoderButtonActive(uint8_t bankNumber,
                                uint8_t position,
                                bool active);

    bool isEncoderButtonActive(uint8_t bankNumber,
                               uint8_t position) const;

    bool setEncoderButtonName(uint8_t bankNumber,
                              uint8_t position,
                              const std::string& name);

    bool setEncoderButtonMidiNote(uint8_t bankNumber,
                                  uint8_t position,
                                  std::optional<uint8_t> note);

    bool setEncoderButtonFunction(uint8_t bankNumber,
                                  uint8_t position,
                                  ButtonFunction function);

    bool setEncoderButtonMode(uint8_t bankNumber,
                              uint8_t position,
                              ButtonMode mode);

    // ========================================================
    // TOEGANG TOT DE ALGEMENE KNOPPEN
    // ========================================================

    const ButtonConfig* getButton(uint8_t buttonNumber) const;

    bool setButtonActive(uint8_t buttonNumber,
                         bool active);

    bool setButtonName(uint8_t buttonNumber,
                       const std::string& name);

    bool setButtonMidiChannel(uint8_t buttonNumber,
                              uint8_t channel);

    bool setButtonMidiNote(uint8_t buttonNumber,
                           std::optional<uint8_t> note);

    bool setButtonFunction(uint8_t buttonNumber,
                           ButtonFunction function);

    bool setButtonMode(uint8_t buttonNumber,
                       ButtonMode mode);

    bool setButtonTargetBank(uint8_t buttonNumber,
                             std::optional<uint8_t> bankNumber);

    // ========================================================
    // RESETCONFIGURATIE VAN DE MULTIFUNCTIONELE KNOP
    // ========================================================

    bool setButtonResetCurrentBank(bool enabled);

    bool setButtonResetAllBanks(bool enabled);

    bool setButtonResetBanks(const std::array<bool, 8>& resetBanks);
};
} // namespace Configuration

#endif // CONFIG_H