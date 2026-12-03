#include "config.h"

// Initialiseert de configuratie.
Config::Config(const IDManager& idManager)
{
    // Initialiseert alle objecten per elementtype.
    for (uint8_t i = 0; i < objects.size(); i++)
    {
        ElementType type = static_cast<ElementType>(i);

        // Haalt de maximale capaciteit op.
        uint8_t capacity = idManager.getMaxCapacity(type);

        // Maakt een ObjectConfig aan voor elk object.
        for (uint8_t objectNumber = 1; objectNumber <= capacity; objectNumber++)
        {
            ObjectConfig object;

            // Genereert het volledige ID.
            object.id = idManager.getID(type, objectNumber);

            // Voegt het object toe aan de juiste categorie.
            objects[i].push_back(object);
        }
    }
}

// Stelt de configuratie in op basis van geselecteerde objectnummers.
void Config::setObjectNumbers(
    ElementType type,
    const std::vector<uint8_t>& objectNumbers,
    const IDManager& idManager)
{
    // Bepaalt de index van het elementtype.
    uint8_t index = static_cast<uint8_t>(type);

    // Controleert of het elementtype geldig is.
    if (index >= objects.size())
        return;

    // Haalt de maximale capaciteit op.
    uint8_t maxCapacity = getMaxCapacity(type, idManager);

    // Controleert elk geselecteerd objectnummer.
    for (uint8_t objectNumber : objectNumbers)
    {
        if (objectNumber == 0 || objectNumber > maxCapacity)
            continue;
    }
}

// Geeft de maximale capaciteit terug voor een elementtype.
uint8_t Config::getMaxCapacity(
    ElementType type,
    const IDManager& idManager) const
{
    // Haalt de maximale capaciteit op voor dit elementtype.
    return idManager.getMaxCapacity(type);
}

// Geeft de volledige lijst met objectconfiguraties terug.
const std::vector<ObjectConfig>& Config::getObjects(ElementType type) const
{
    // Bepaalt de index van het elementtype.
    uint8_t index = static_cast<uint8_t>(type);

    // Controleert of het elementtype geldig is.
    if (index >= objects.size())
    {
        static const std::vector<ObjectConfig> emptyObjects;
        return emptyObjects;
    }

    return objects[index];
}

// Stelt de naam in van een object.
bool Config::setObjectName(
    ElementType type,
    uint8_t objectNumber,
    const std::string& name)
{
    // Bepaalt de index van het elementtype.
    uint8_t index = static_cast<uint8_t>(type);

    // Controleert of het elementtype geldig is.
    if (index >= objects.size())
        return false;

    // Controleert of het objectnummer geldig is.
    if (objectNumber == 0 || objectNumber > objects[index].size())
        return false;

    // Slaat de naam op bij het overeenkomstige object.
    objects[index][objectNumber - 1].name = name;

    return true;
}

// Geeft de naam van een object terug.
std::string Config::getObjectName(
    ElementType type,
    uint8_t objectNumber) const
{
    // Bepaalt de index van het elementtype.
    uint8_t index = static_cast<uint8_t>(type);

    // Controleert of het elementtype geldig is.
    if (index >= objects.size())
        return "";

    // Controleert of het objectnummer geldig is.
    if (objectNumber == 0 || objectNumber > objects[index].size())
        return "";

    return objects[index][objectNumber - 1].name;
}

// Stelt de MIDI CC-waarde in van een object.
bool Config::setMidiCC(
    ElementType type,
    uint8_t objectNumber,
    uint8_t value)
{
    // Bepaalt de index van het elementtype.
    uint8_t index = static_cast<uint8_t>(type);

    // Controleert of het elementtype geldig is.
    if (index >= objects.size())
        return false;

    // Controleert of het objectnummer geldig is.
    if (objectNumber == 0 || objectNumber > objects[index].size())
        return false;

    // Slaat de MIDI CC-waarde op bij het overeenkomstige object.
    objects[index][objectNumber - 1].midiCC = value;

    return true;
}

// Geeft de MIDI CC-waarde van een object terug.
uint8_t Config::getMidiCC(
    ElementType type,
    uint8_t objectNumber) const
{
    // Bepaalt de index van het elementtype.
    uint8_t index = static_cast<uint8_t>(type);

    // Controleert of het elementtype geldig is.
    if (index >= objects.size())
        return 0;

    // Controleert of het objectnummer geldig is.
    if (objectNumber == 0 || objectNumber > objects[index].size())
        return 0;

    return objects[index][objectNumber - 1].midiCC;
}

// Stelt het MIDI Note-nummer in van een object.
bool Config::setMidiNote(
    ElementType type,
    uint8_t objectNumber,
    uint8_t value)
{
    // Bepaalt de index van het elementtype.
    uint8_t index = static_cast<uint8_t>(type);

    // Controleert of het elementtype geldig is.
    if (index >= objects.size())
        return false;

    // Controleert of het objectnummer geldig is.
    if (objectNumber == 0 || objectNumber > objects[index].size())
        return false;

    // Slaat het MIDI Note-nummer op bij het overeenkomstige object.
    objects[index][objectNumber - 1].midiNote = value;

    return true;
}

// Geeft het MIDI Note-nummer van een object terug.
uint8_t Config::getMidiNote(
    ElementType type,
    uint8_t objectNumber) const
{
    // Bepaalt de index van het elementtype.
    uint8_t index = static_cast<uint8_t>(type);

    // Controleert of het elementtype geldig is.
    if (index >= objects.size())
        return 0;

    // Controleert of het objectnummer geldig is.
    if (objectNumber == 0 || objectNumber > objects[index].size())
        return 0;

    return objects[index][objectNumber - 1].midiNote;
}