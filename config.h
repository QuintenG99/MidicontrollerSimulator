#ifndef CONFIG_H
#define CONFIG_H

#include <vector>
#include <array>
#include <cstdint>

#include "elementtype.h"
#include "idmanager.h"
#include "objectconfig.h"

class Config
{
private:

    // OBJECTCONFIG
    std::array<std::vector<ObjectConfig>, 5> objects; // Lijst met objectconfiguraties per elementtype.

public:

    // OBJECTEN INITIALISEREN

    // Initialiseert de configuratie.
    Config(const IDManager& idManager);

    // Stelt de configuratie in op basis van geselecteerde objectnummers.
    void setObjectNumbers(ElementType type, const std::vector<uint8_t>& objectNumbers, const IDManager& idManager);

    // Geeft de maximale capaciteit terug voor een elementtype.
    uint8_t getMaxCapacity(ElementType type, const IDManager& idManager) const;

    // Geeft de volledige lijst met objectconfiguraties terug.
    const std::vector<ObjectConfig>& getObjects(ElementType type) const;

    //

    // OBJECTNAMEN

    // Stelt de naam in van een object.
    bool setObjectName(ElementType type, uint8_t objectNumber, const std::string& name);

    // Geeft de naam van een object terug.
    std::string getObjectName(ElementType type, uint8_t objectNumber) const;

    //

    // MIDI CONFIGURATIE

    // Stelt de MIDI CC-waarde in van een object.
    bool setMidiCC(ElementType type, uint8_t objectNumber, uint8_t value);

    // Geeft de MIDI CC-waarde van een object terug.
    uint8_t getMidiCC(ElementType type, uint8_t objectNumber) const;

    // Stelt het MIDI Note-nummer in van een object.
    bool setMidiNote(ElementType type, uint8_t objectNumber, uint8_t value);

    // Geeft het MIDI Note-nummer van een object terug.
    uint8_t getMidiNote(ElementType type, uint8_t objectNumber) const;

    //

};

#endif // CONFIG_H