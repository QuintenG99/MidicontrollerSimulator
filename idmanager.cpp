#include "idmanager.h"
#include "elementtype.h"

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
    if (objectNumber == 0 || objectNumber >= INVALID_OBJECT_ID ||
        objectNumber > getMaxCapacity(type))
    {
        return (static_cast<uint16_t>(type) << 7) | INVALID_OBJECT_ID;
    }

    return (static_cast<uint16_t>(type) << 7) | objectNumber;
}
