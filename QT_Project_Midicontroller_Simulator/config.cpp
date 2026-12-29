#include "config.h"
#include "midilimits.h"

namespace Configuration
{
using namespace Midi;

// ============================================================
// CONSTRUCTOR
// ============================================================

Config::Config(const IDManager& idManager)
{
    // Initialiseer de banken en encoders
    for (uint8_t bankNumber = 1; bankNumber <= banks.size(); bankNumber++)
    {
        BankConfig& bank = banks[bankNumber - 1];

        bank.id = idManager.getID(ElementType::BANK, bankNumber);

        for (uint8_t position = 1; position <= bank.encoders.size(); position++)
        {
            EncoderConfig& encoder = bank.encoders[position - 1];

            uint8_t encoderNumber = ((bankNumber - 1) * 8) + position;

            encoder.id = idManager.getID(ElementType::ENCODER, encoderNumber);

            encoder.button.id = idManager.getID(ElementType::BUTTON, encoderNumber);
        }
    }

    // Initialiseer de algemene knoppen
    for (uint8_t i = 0; i < buttons.size(); i++)
    {
        uint8_t buttonNumber = 65 + i;

        buttons[i].id = idManager.getID(ElementType::BUTTON, buttonNumber);
    }
}

// ============================================================
// INTERNE TOEGANG
// ============================================================

BankConfig* Config::getMutableBank(uint8_t bankNumber)
{
    if (bankNumber == 0 || bankNumber > banks.size())
        return nullptr;

    return &banks[bankNumber - 1];
}

EncoderConfig* Config::getMutableEncoder(uint8_t bankNumber,
                                         uint8_t position)
{
    BankConfig* bank = getMutableBank(bankNumber);

    if (bank == nullptr || position == 0 || position > bank->encoders.size())
        return nullptr;

    return &bank->encoders[position - 1];
}

EncoderButtonConfig* Config::getMutableEncoderButton(uint8_t bankNumber,
                                                     uint8_t position)
{
    EncoderConfig* encoder = getMutableEncoder(bankNumber, position);

    if (encoder == nullptr)
        return nullptr;

    return &encoder->button;
}

ButtonConfig* Config::getMutableButton(uint8_t buttonNumber)
{
    if (buttonNumber < 65 || buttonNumber > 73)
        return nullptr;

    return &buttons[buttonNumber - 65];
}

// ============================================================
// AANTAL BANKEN
// ============================================================

bool Config::setBankCount(uint8_t count)
{
    if (count > banks.size())
        return false;

    // Banken die nog gebruikt worden, mogen niet verwijderd worden
    // Vereiste 38: at least 4 useful const references for variables
    // ButtonConfig bevat onder andere een string en een array. Met const& wordt niets gekopieerd,
    // en de controle kan de knoppen niet per ongeluk aanpassen.
    for (const ButtonConfig& button : buttons)
    {
        if (button.targetBank.has_value() &&
            *button.targetBank > count)
        {
            return false;
        }

        for (uint8_t i = count; i < button.resetBanks.size(); i++)
        {
            if (button.resetBanks[i])
                return false;
        }
    }

    bankCount = count;
    return true;
}

uint8_t Config::getBankCount() const
{
    return bankCount;
}

// ============================================================
// TOEGANG TOT DE BANKEN
// ============================================================

const BankConfig* Config::getBank(uint8_t bankNumber) const
{
    if (bankNumber == 0 || bankNumber > banks.size())
        return nullptr;

    return &banks[bankNumber - 1];
}

// ============================================================
// BANKNAAM
// ============================================================

bool Config::setBankName(uint8_t bankNumber,
                         const std::string& name)
{
    BankConfig* bank = getMutableBank(bankNumber);

    if (bank == nullptr)
        return false;

    bank->name = name;

    return true;
}

// ============================================================
// LEDKLEUR VAN DE BANK
// ============================================================

bool Config::setBankLedColor(uint8_t bankNumber,
                             std::optional<Color> color)
{
    BankConfig* bank = getMutableBank(bankNumber);

    if (bank == nullptr)
        return false;

    bank->ledColor = color;

    return true;
}

// ============================================================
// TOEGANG TOT DE ENCODERS
// ============================================================

const EncoderConfig* Config::getEncoder(uint8_t bankNumber,
                                        uint8_t position) const
{
    const BankConfig* bank = getBank(bankNumber);

    if (bank == nullptr || position == 0 || position > bank->encoders.size())
        return nullptr;

    return &bank->encoders[position - 1];
}

// ============================================================
// ENCODER ACTIVEREN
// ============================================================

bool Config::setEncoderActive(uint8_t bankNumber,
                              uint8_t position,
                              bool active)
{
    BankConfig* bank = getMutableBank(bankNumber);

    if (bank == nullptr || position == 0 || position > bank->activeEncoders.size())
        return false;

    bank->activeEncoders[position - 1] = active;

    return true;
}

bool Config::isEncoderActive(uint8_t bankNumber,
                             uint8_t position) const
{
    const BankConfig* bank = getBank(bankNumber);

    if (bank == nullptr || position == 0 || position > bank->activeEncoders.size())
        return false;

    return bank->activeEncoders[position - 1];
}

// ============================================================
// NAAM VAN DE ENCODER
// ============================================================

bool Config::setEncoderName(uint8_t bankNumber,
                            uint8_t position,
                            const std::string& name)
{
    EncoderConfig* encoder = getMutableEncoder(bankNumber, position);

    if (encoder == nullptr)
        return false;

    encoder->name = name;

    return true;
}

// ============================================================
// MIDI-KANAAL VAN DE ENCODER
// ============================================================

bool Config::setEncoderMidiChannel(uint8_t bankNumber,
                                   uint8_t position,
                                   std::optional<uint8_t> channel)
{
    EncoderConfig* encoder = getMutableEncoder(bankNumber, position);

    if (encoder == nullptr)
        return false;

    if (channel.has_value() && !isValidMidiChannel(*channel))
        return false;

    encoder->midiChannel = channel;

    return true;
}

// ============================================================
// CC-NUMMER VAN DE ENCODER
// ============================================================

bool Config::setEncoderMidiNote(uint8_t bankNumber,
                                uint8_t position,
                                std::optional<uint8_t> note)
{
    EncoderConfig* encoder = getMutableEncoder(bankNumber, position);

    if (encoder == nullptr)
        return false;

    if (note.has_value() && !isValidMidiValue(*note))
        return false;

    encoder->midiNote = note;

    return true;
}

// ============================================================
// MIDI CC-BEREIK VAN DE ENCODER
// ============================================================

bool Config::setEncoderMidiCCRange(uint8_t bankNumber,
                                   uint8_t position,
                                   uint8_t minValue,
                                   uint8_t maxValue)
{
    EncoderConfig* encoder = getMutableEncoder(bankNumber, position);

    if (encoder == nullptr)
        return false;

    if (!isValidMidiValue(minValue) || !isValidMidiValue(maxValue) || minValue > maxValue)
        return false;

    encoder->minMidiCCValue = minValue;
    encoder->maxMidiCCValue = maxValue;

    return true;
}

// ============================================================
// LEDKLEUR VAN DE ENCODER
// ============================================================

bool Config::setEncoderLedColor(uint8_t bankNumber,
                                uint8_t position,
                                std::optional<Color> color)
{
    EncoderConfig* encoder = getMutableEncoder(bankNumber, position);

    if (encoder == nullptr)
        return false;

    encoder->ledColor = color;

    return true;
}

// ============================================================
// TOEGANG TOT DE ENCODERKNOP
// ============================================================

const EncoderButtonConfig* Config::getEncoderButton(uint8_t bankNumber,
                                                    uint8_t position) const
{
    const EncoderConfig* encoder = getEncoder(bankNumber, position);

    if (encoder == nullptr)
        return nullptr;

    return &encoder->button;
}

// ============================================================
// ENCODERKNOP ACTIVEREN
// ============================================================

bool Config::setEncoderButtonActive(uint8_t bankNumber,
                                    uint8_t position,
                                    bool active)
{
    EncoderButtonConfig* button = getMutableEncoderButton(bankNumber, position);

    if (button == nullptr)
        return false;

    button->active = active;

    return true;
}

bool Config::isEncoderButtonActive(uint8_t bankNumber,
                                   uint8_t position) const
{
    const EncoderButtonConfig* button = getEncoderButton(bankNumber, position);

    if (button == nullptr)
        return false;

    return button->active;
}

// ============================================================
// NAAM VAN DE ENCODERKNOP
// ============================================================

bool Config::setEncoderButtonName(uint8_t bankNumber,
                                  uint8_t position,
                                  const std::string& name)
{
    EncoderButtonConfig* button = getMutableEncoderButton(bankNumber, position);

    if (button == nullptr)
        return false;

    button->name = name;

    return true;
}

// ============================================================
// MIDI-NOOT VAN DE ENCODERKNOP
// ============================================================

bool Config::setEncoderButtonMidiNote(uint8_t bankNumber,
                                      uint8_t position,
                                      std::optional<uint8_t> note)
{
    EncoderButtonConfig* button = getMutableEncoderButton(bankNumber, position);

    if (button == nullptr)
        return false;

    if (note.has_value() && !isValidMidiValue(*note))
        return false;

    button->midiNote = note;

    return true;
}

// ============================================================
// FUNCTIE VAN DE ENCODERKNOP
// ============================================================

bool Config::setEncoderButtonFunction(uint8_t bankNumber,
                                      uint8_t position,
                                      ButtonFunction function)
{
    EncoderButtonConfig* button = getMutableEncoderButton(bankNumber, position);

    if (button == nullptr)
        return false;

    if (function != ButtonFunction::ENCODER_RESET &&
        function != ButtonFunction::NOTE)
        return false;

    button->function = function;

    return true;
}

// ============================================================
// MODUS VAN DE ENCODERKNOP
// ============================================================

bool Config::setEncoderButtonMode(uint8_t bankNumber,
                                  uint8_t position,
                                  ButtonMode mode)
{
    EncoderButtonConfig* button = getMutableEncoderButton(bankNumber, position);

    if (button == nullptr)
        return false;

    if (mode != ButtonMode::MOMENTARY &&
        mode != ButtonMode::ON_OFF)
        return false;

    button->mode = mode;

    return true;
}

// ============================================================
// TOEGANG TOT DE ALGEMENE KNOPPEN
// ============================================================

const ButtonConfig* Config::getButton(uint8_t buttonNumber) const
{
    if (buttonNumber < 65 || buttonNumber > 73)
        return nullptr;

    return &buttons[buttonNumber - 65];
}

// ============================================================
// ALGEMENE KNOP ACTIVEREN
// ============================================================

bool Config::setButtonActive(uint8_t buttonNumber,
                             bool active)
{
    ButtonConfig* button = getMutableButton(buttonNumber);

    if (button == nullptr)
        return false;

    button->active = active;

    return true;
}

// ============================================================
// NAAM VAN EEN ALGEMENE KNOP
// ============================================================

bool Config::setButtonName(uint8_t buttonNumber,
                           const std::string& name)
{
    ButtonConfig* button = getMutableButton(buttonNumber);

    if (button == nullptr)
        return false;

    button->name = name;

    return true;
}

// ============================================================
// MIDI-KANAAL VAN EEN ALGEMENE KNOP
// ============================================================

// Vereiste 32: useful getters and setters for member variables
// MIDI kent alleen kanaal 1 tot 16. De setter weigert elke andere waarde, zodat er via het scherm
// of via een presetbestand nooit een ongeldig kanaal in de configuratie komt.
bool Config::setButtonMidiChannel(uint8_t buttonNumber,
                                  uint8_t channel)
{
    ButtonConfig* button = getMutableButton(buttonNumber);

    if (button == nullptr)
        return false;

    if (!isValidMidiChannel(channel))
        return false;

    button->midiChannel = channel;

    return true;
}

// ============================================================
// MIDI-NOOT VAN EEN ALGEMENE KNOP
// ============================================================

bool Config::setButtonMidiNote(uint8_t buttonNumber,
                               std::optional<uint8_t> note)
{
    ButtonConfig* button = getMutableButton(buttonNumber);

    if (button == nullptr)
        return false;

    if (note.has_value() && !isValidMidiValue(*note))
        return false;

    button->midiNote = note;

    return true;
}

// ============================================================
// FUNCTIE VAN EEN ALGEMENE KNOP
// ============================================================

bool Config::setButtonFunction(uint8_t buttonNumber,
                               ButtonFunction function)
{
    ButtonConfig* button = getMutableButton(buttonNumber);

    if (button == nullptr)
        return false;

    if (buttonNumber <= 72)
    {
        if (function != ButtonFunction::NOTE &&
            function != ButtonFunction::BANK_CHANGE)
            return false;
    }
    else
    {
        if (function != ButtonFunction::NOTE &&
            function != ButtonFunction::BANK_RESET)
            return false;
    }

    button->function = function;

    return true;
}

// ============================================================
// MODUS VAN EEN ALGEMENE KNOP
// ============================================================

bool Config::setButtonMode(uint8_t buttonNumber,
                           ButtonMode mode)
{
    ButtonConfig* button = getMutableButton(buttonNumber);

    if (button == nullptr)
        return false;

    if (mode != ButtonMode::MOMENTARY &&
        mode != ButtonMode::ON_OFF)
        return false;

    button->mode = mode;

    return true;
}

// ============================================================
// DOELBANK VAN EEN ALGEMENE KNOP
// ============================================================

bool Config::setButtonTargetBank(uint8_t buttonNumber,
                                 std::optional<uint8_t> bankNumber)
{
    ButtonConfig* button = getMutableButton(buttonNumber);

    if (button == nullptr || buttonNumber == 73)
        return false;

    if (bankNumber.has_value() &&
        (*bankNumber == 0 || *bankNumber > bankCount))
        return false;

    button->targetBank = bankNumber;

    return true;
}

// ============================================================
// MULTIFUNCTIONELE KNOP: HUIDIGE BANK RESETTEN
// ============================================================

bool Config::setButtonResetCurrentBank(bool enabled)
{
    ButtonConfig* button = getMutableButton(73);

    if (button == nullptr)
        return false;

    button->resetCurrentBank = enabled;

    if (enabled)
    {
        button->resetAllBanks = false;
        button->resetBanks.fill(false);
    }

    return true;
}

// ============================================================
// MULTIFUNCTIONELE KNOP: ALLE BANKEN RESETTEN
// ============================================================

bool Config::setButtonResetAllBanks(bool enabled)
{
    ButtonConfig* button = getMutableButton(73);

    if (button == nullptr)
        return false;

    button->resetAllBanks = enabled;

    if (enabled)
    {
        button->resetCurrentBank = false;
        button->resetBanks.fill(false);
    }

    return true;
}

// ============================================================
// MULTIFUNCTIONELE KNOP: GEKOZEN BANKEN RESETTEN
// ============================================================

bool Config::setButtonResetBanks(const std::array<bool, 8>& resetBanks)
{
    ButtonConfig* button = getMutableButton(73);

    if (button == nullptr)
        return false;

    for (uint8_t i = 0; i < resetBanks.size(); i++)
    {
        if (resetBanks[i] && (i + 1) > bankCount)
            return false;
    }

    button->resetBanks = resetBanks;

    bool anyBankSelected = false;

    for (bool selected : resetBanks)
    {
        if (selected)
        {
            anyBankSelected = true;
            break;
        }
    }

    if (anyBankSelected)
    {
        button->resetCurrentBank = false;
        button->resetAllBanks = false;
    }

    return true;
}
} // namespace Configuration
