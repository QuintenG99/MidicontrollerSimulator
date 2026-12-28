#include "idmanager.h"
#include "elementtype.h"

namespace Configuration
{
uint8_t IDManager::getMaxCapacity(ElementType type) const
{
    switch (type)
    {
    case ElementType::LCD:
        return MAX_LCD;

    case ElementType::LEDRING:
        return MAX_LEDRINGS;

    case ElementType::BANK:
        return MAX_BANKS;

    case ElementType::ENCODER:
        return MAX_ENCODERS;

    case ElementType::BUTTON:
        return MAX_BUTTONS;
    }

    return 0;
}

    uint16_t IDManager::getID(ElementType type, uint8_t objectNumber) const
{
    uint8_t capacity = getMaxCapacity(type);

    if (capacity == 0 ||
        objectNumber == 0 ||
        objectNumber > capacity ||
        objectNumber >= INVALID_OBJECT_ID)
    {
        return (static_cast<uint16_t>(type) << 7) | INVALID_OBJECT_ID;
    }

    return (static_cast<uint16_t>(type) << 7) | objectNumber;
}

// Geeft de LED-ring terug die aan een encoder gekoppeld is.
uint8_t IDManager::getLedringForEncoder(uint8_t encoderNumber) const
{
    // Controleert of het encodernummer geldig is.
    if (encoderNumber == 0 || encoderNumber > getMaxCapacity(ElementType::ENCODER))
        return 0;

    // Bepaalt de gekoppelde LED-ring.
    return ((encoderNumber - 1) % getMaxCapacity(ElementType::LEDRING)) + 1;
}

// Geeft de encoder terug die aan een button gekoppeld is.
uint8_t IDManager::getEncoderForButton(uint8_t buttonNumber) const
{
    // Controleert of het buttonnummer geldig is.
    if (buttonNumber == 0 || buttonNumber > 64)
        return 0;

    // Buttons 1 tot 64 zijn rechtstreeks gekoppeld aan encoders 1 tot 64.
    return buttonNumber;
}

IDManager::IDManager() = default;
} // namespace Configuration
