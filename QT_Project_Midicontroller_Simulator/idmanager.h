#ifndef IDMANAGER_H
#define IDMANAGER_H

#include <cstdint>
#include "elementtype.h"

namespace Configuration
{
class IDManager
{
private:
    // Maximaal aantal per soort element
    static constexpr uint8_t MAX_LCD       = 1;
    static constexpr uint8_t MAX_LEDRINGS  = 8;
    static constexpr uint8_t MAX_BANKS     = 8;
    static constexpr uint8_t MAX_ENCODERS  = 64;
    static constexpr uint8_t MAX_BUTTONS   = 73;

    // Bij een ongeldig ID wordt de categorie + 1111111 teruggegeven
    static constexpr uint8_t INVALID_OBJECT_ID = 127;

public:
    IDManager();

    // Geeft het maximale aantal van een soort element terug
    uint8_t getMaxCapacity(ElementType type) const;

    // Maakt een uniek ID voor een element
    uint16_t getID(ElementType type, uint8_t objectNumber) const;

    // Geeft de LED-ring terug die aan een encoder gekoppeld is.
    uint8_t getLedringForEncoder(uint8_t encoderNumber) const;

    // Geeft de encoder terug die aan een knop gekoppeld is.
    uint8_t getEncoderForButton(uint8_t buttonNumber) const;
};
} // namespace Configuration

#endif
