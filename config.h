#ifndef CONFIG_H
#define CONFIG_H

#include <vector>
#include <cstdint>

#include "elementtype.h"
#include "idmanager.h"

class Config
{
private:
    ElementType type;               // Type element dat deze configuratie beheert.
    std::vector<uint16_t> ids;      // Lijst met gegenereerde ID's.
    uint8_t maxCapacity = 0;        // Maximale capaciteit voor dit elementtype.

public:

    //ID OPVRAGEN EN BINNEKRIJGEN
        // Initialiseert de configuratie met een specifiek elementtype.
        Config(ElementType type);

        // Stelt de configuratie in op basis van geselecteerde objectnummers.
        void setObjectNumbers(const std::vector<uint8_t>& objectNumbers, const IDManager& idManager);

        // Geeft de maximale capaciteit van deze configuratie terug.
        uint8_t getMaxCapacity() const;

        // Voegt een object-ID toe aan de configuratie.
        bool setObjectID(uint8_t objectNumber, const IDManager& idManager);

        // Geeft de volledige lijst met ID's terug.
        const std::vector<uint16_t>& getIDs() const;
    //


};

#endif // CONFIG_H