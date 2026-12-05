#ifndef CONFIG_H
#define CONFIG_H

#include <vector>
#include <array>
#include <cstdint>
#include <string>
#include <optional>

#include "elementtype.h"
#include "idmanager.h"
#include "objectconfig.h"
#include "buttonfunction.h"
#include "buttonmode.h"
#include "color.h"

    class Config
{
private:
    // Objectconfiguraties
    std::array<std::vector<ObjectConfig>, 5> objects;

    // Bankconfiguratie
    uint8_t bankCount = 0;
    std::array<std::array<bool, 8>, 8> encoderActive{};

    // LED-ringkleuren per bank en encoderpositie
    std::array<std::array<std::optional<Color>, 8>, 8> bankLedringColors{};
    std::array<std::optional<Color>, 8> bankColors{};

    // Hulpfuncties
    ObjectConfig* getObject(ElementType type, uint8_t objectNumber);
    const ObjectConfig* getObject(ElementType type, uint8_t objectNumber) const;

    bool isValidButtonNumber(uint8_t buttonNumber) const;
    bool isValidButtonFunction(uint8_t buttonNumber, ButtonFunction function) const;
    bool hasMidiNote(uint8_t buttonNumber) const;

    bool isValidBankNumber(uint8_t bankNumber) const;
    bool isValidEncoderPosition(uint8_t encoderPosition) const;

    //Reset
    void initialize(const IDManager& idManager);

public:
    // Initialisatie
    Config(const IDManager& idManager);
    const std::vector<ObjectConfig>& getObjects(ElementType type) const;

    // Banken en encoders
    bool setBankCount(uint8_t bankCount);
    uint8_t getBankCount() const;
    bool setEncoderActive(uint8_t bankNumber, uint8_t encoderPosition, bool active);
    bool isEncoderActive(uint8_t bankNumber, uint8_t encoderPosition) const;

    // Objectconfiguratie
    bool setObjectName(ElementType type, uint8_t objectNumber, const std::string& name);
    std::optional<std::string> getObjectName(ElementType type, uint8_t objectNumber) const;

    bool setMidiNote(ElementType type, uint8_t objectNumber, uint8_t value);
    std::optional<uint8_t> getMidiNote(ElementType type, uint8_t objectNumber) const;

    // MIDI CC-bereik
    bool setMinMidiCCValue(uint8_t encoderNumber, uint8_t value);
    uint8_t getMinMidiCCValue(uint8_t encoderNumber) const;
    bool setMaxMidiCCValue(uint8_t encoderNumber, uint8_t value);
    uint8_t getMaxMidiCCValue(uint8_t encoderNumber) const;

    // MIDI-kanaal
    bool setMidiChannel(ElementType type, uint8_t objectNumber, uint8_t value);
    std::optional<uint8_t> getMidiChannel(ElementType type, uint8_t objectNumber) const;

    // Buttons
    bool setButtonFunction(uint8_t buttonNumber, ButtonFunction function);
    std::optional<ButtonFunction> getButtonFunction(uint8_t buttonNumber) const;

    bool setButtonMode(uint8_t buttonNumber, ButtonMode mode);
    std::optional<ButtonMode> getButtonMode(uint8_t buttonNumber) const;

    bool setButtonTargetEncoder(uint8_t buttonNumber, uint8_t encoderNumber);
    std::optional<uint8_t> getButtonTargetEncoder(uint8_t buttonNumber) const;

    bool setButtonTargetBank(uint8_t buttonNumber, uint8_t bankNumber);
    std::optional<uint8_t> getButtonTargetBank(uint8_t buttonNumber) const;

    // LED-ringen
    bool setLedringColor(uint8_t bankNumber, uint8_t encoderPosition, const Color& color);
    std::optional<Color> getLedringColor(uint8_t bankNumber, uint8_t encoderPosition) const;

    bool setBankColor(uint8_t bankNumber, const Color& color);
    std::optional<Color> getBankColor(uint8_t bankNumber) const;
};

#endif // CONFIG_H


/*

## Standaardwaarden

| Object | Naam | MIDI Note | MIDI CC-bereik |
|---|---|---|---|
| LCD | Leeg | Geen | Niet van toepassing |
| Bank | Leeg | Geen | Niet van toepassing |
| Encoder | Leeg | Geen | 0–127 |
| Button | Leeg | Geen | Niet van toepassing |
| LED-ring | nullopt | Geen | Niet van toepassing |

## Validatie

De klasse controleert bij het aanpassen van gegevens:
- Of het elementtype geldig is.
- Of het objectnummer bestaat.
- Of de MIDI Note tussen 0 en 127 ligt.
- Of de MIDI CC-waarde tussen 0 en 127 ligt.
- Of de minimumwaarde niet groter is dan de maximumwaarde.
- Of het objecttype de gevraagde functionaliteit ondersteunt.

**Kort samengevat:** Config is de centrale opslag- en beheersklasse voor de instellingen van alle objecten van je MIDI-controller.
*/