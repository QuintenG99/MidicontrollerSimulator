#include "config.h"

// Initialiseert de configuratie met het gekozen elementtype.
Config::Config(ElementType type)
    : type(type)
{
}

// Ontvangt een lijst met geselecteerde objectnummers.
void Config::setObjectNumbers(
    const std::vector<uint8_t>& objectNumbers,
    const IDManager& idManager)
{
    // Verwijdert de vorige configuratie.
    ids.clear();

    // Haalt de maximale capaciteit op voor dit elementtype.
    maxCapacity = idManager.getMaxCapacity(type);

    // Genereert een ID voor elk geselecteerd objectnummer.
    for (uint8_t objectNumber : objectNumbers)
    {
        setObjectID(objectNumber, idManager);
    }
}

// Geeft de maximale capaciteit terug.
uint8_t Config::getMaxCapacity() const
{
    return maxCapacity;
}

// Controleert en voegt een object-ID toe.
bool Config::setObjectID(
    uint8_t objectNumber,
    const IDManager& idManager)
{
    // Controleert of het objectnummer binnen de geldige grenzen valt.
    if (objectNumber == 0 || objectNumber > maxCapacity)
        return false;

    // Laat IDManager het volledige ID genereren.
    uint16_t newID = idManager.getID(type, objectNumber);

    // Controleert of het gegenereerde ID geldig is.
    if (newID == idManager.getID(type, 127))
        return false;

    // Voegt het gegenereerde ID toe aan de configuratie.
    ids.push_back(newID);

    return true;
}

// Geeft de lijst met ID's terug zonder externe aanpassingen toe te laten.
const std::vector<uint16_t>& Config::getIDs() const
{
    return ids;
}