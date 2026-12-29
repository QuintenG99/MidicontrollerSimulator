#ifndef IDMANAGER_H
#define IDMANAGER_H

#include <cstdint>
#include "elementtype.h"

namespace Configuration
{
class IDManager
{
private:
    // Maximum capacity per element category
    static constexpr uint8_t MAX_LCD       = 1;
    static constexpr uint8_t MAX_LEDRINGS  = 8;
    static constexpr uint8_t MAX_BANKS     = 8;
    static constexpr uint8_t MAX_ENCODERS  = 64;
    static constexpr uint8_t MAX_BUTTONS   = 73;

    //als er een invalid ID is wordt category + 1111111 meegegeven aan de klass
    static constexpr uint8_t INVALID_OBJECT_ID = 127;

public:
    IDManager();

    //returns maximum capacity of an element category
    uint8_t getMaxCapacity(ElementType type) const;

    //Generates a unique ID for an element/
    uint16_t getID(ElementType type, uint8_t objectNumber) const;

    // Geeft de LED-ring terug die aan een encoder gekoppeld is.
    uint8_t getLedringForEncoder(uint8_t encoderNumber) const;

    // Geeft de encoder terug die aan een button gekoppeld is.
    uint8_t getEncoderForButton(uint8_t buttonNumber) const;
};
} // namespace Configuration

#endif
