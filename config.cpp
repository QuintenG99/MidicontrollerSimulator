// TO DO SPLITSING CONFIG HET IS TE DRUK GEWORDEN

/*
| Klasse | Verantwoordelijkheid |
|---|---|
| `Config` | Algemene configuratie coördineren |
| `MidiConfig` | MIDI Notes, kanalen en CC-instellingen |
| `BankConfig` | Banken en actieve encoders beheren |
| `ButtonConfig` | Buttonfuncties, modi en doelinstellingen beheren |
| `IDManager` | ID's genereren en hardwarekoppelingen beheren |
*/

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

            // Koppelt buttons 1 tot 64 aan hun overeenkomstige encoder.
            if (type == ElementType::BUTTON && objectNumber <= 64)
                object.targetEncoder = idManager.getEncoderForButton(objectNumber);

            // LEDRING krijgt geen naam.
            if (type != ElementType::LEDRING)
                object.name = "";

            // Initialiseert het MIDI CC-bereik van encoders.
            if (type == ElementType::ENCODER)
                object.maxMidiCCValue = 127;

            // Voegt het object toe aan de juiste categorie.
            objects[i].push_back(object);
        }
    }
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

    // LEDRING kan geen naam krijgen.
    if (type == ElementType::LEDRING)
        return false;

    // Controleert of het objectnummer geldig is.
    if (objectNumber == 0 || objectNumber > objects[index].size())
        return false;

    // Slaat de naam op bij het overeenkomstige object.
    objects[index][objectNumber - 1].name = name;

    return true;
}

// Geeft de naam van een object terug.
std::optional<std::string> Config::getObjectName(
    ElementType type,
    uint8_t objectNumber) const
{
    // Bepaalt de index van het elementtype.
    uint8_t index = static_cast<uint8_t>(type);

    // Controleert of het elementtype geldig is.
    if (index >= objects.size())
        return std::nullopt;

    // LEDRING heeft geen naam.
    if (type == ElementType::LEDRING)
        return std::nullopt;

    // Controleert of het objectnummer geldig is.
    if (objectNumber == 0 || objectNumber > objects[index].size())
        return std::nullopt;

    return objects[index][objectNumber - 1].name;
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

    // Controleert of het elementtype een MIDI Note ondersteunt.
    if (type != ElementType::ENCODER && type != ElementType::BUTTON)
        return false;

    // Controleert of het objectnummer geldig is.
    if (objectNumber == 0 || objectNumber > objects[index].size())
        return false;

    // Controleert of de MIDI Note-waarde geldig is.
    if (value > 127)
        return false;

    // Slaat het MIDI Note-nummer op bij het overeenkomstige object.
    objects[index][objectNumber - 1].midiNote = value;

    return true;
}

// Geeft het MIDI Note-nummer van een object terug.
std::optional<uint8_t> Config::getMidiNote(
    ElementType type,
    uint8_t objectNumber) const
{
    // Bepaalt de index van het elementtype.
    uint8_t index = static_cast<uint8_t>(type);

    // Controleert of het elementtype geldig is.
    if (index >= objects.size())
        return std::nullopt;

    // Controleert of het elementtype een MIDI Note ondersteunt.
    if (type != ElementType::ENCODER && type != ElementType::BUTTON)
        return std::nullopt;

    // Controleert of het objectnummer geldig is.
    if (objectNumber == 0 || objectNumber > objects[index].size())
        return std::nullopt;

    return objects[index][objectNumber - 1].midiNote;
}

// Stelt de minimale MIDI CC-waarde van een encoder in.
bool Config::setMinMidiCCValue(uint8_t encoderNumber, uint8_t value)
{
    // Bepaalt de index van de encoder.
    uint8_t index = static_cast<uint8_t>(ElementType::ENCODER);

    // Controleert of het encodernummer geldig is.
    if (encoderNumber == 0 || encoderNumber > objects[index].size())
        return false;

    // Controleert of de waarde binnen het MIDI-bereik valt.
    if (value > 127)
        return false;

    // Controleert of de minimumwaarde niet groter is dan de maximumwaarde.
    if (value > objects[index][encoderNumber - 1].maxMidiCCValue)
        return false;

    // Slaat de minimale MIDI CC-waarde op.
    objects[index][encoderNumber - 1].minMidiCCValue = value;

    return true;
}

// Geeft de minimale MIDI CC-waarde van een encoder terug.
uint8_t Config::getMinMidiCCValue(uint8_t encoderNumber) const
{
    // Bepaalt de index van de encoder.
    uint8_t index = static_cast<uint8_t>(ElementType::ENCODER);

    // Controleert of het encodernummer geldig is.
    if (encoderNumber == 0 || encoderNumber > objects[index].size())
        return 0;

    return objects[index][encoderNumber - 1].minMidiCCValue;
}

// Stelt de maximale MIDI CC-waarde van een encoder in.
bool Config::setMaxMidiCCValue(uint8_t encoderNumber, uint8_t value)
{
    // Bepaalt de index van de encoder.
    uint8_t index = static_cast<uint8_t>(ElementType::ENCODER);

    // Controleert of het encodernummer geldig is.
    if (encoderNumber == 0 || encoderNumber > objects[index].size())
        return false;

    // Controleert of de waarde binnen het MIDI-bereik valt.
    if (value > 127)
        return false;

    // Controleert of de maximumwaarde niet kleiner is dan de minimumwaarde.
    if (value < objects[index][encoderNumber - 1].minMidiCCValue)
        return false;

    // Slaat de maximale MIDI CC-waarde op.
    objects[index][encoderNumber - 1].maxMidiCCValue = value;

    return true;
}

// Geeft de maximale MIDI CC-waarde van een encoder terug.
uint8_t Config::getMaxMidiCCValue(uint8_t encoderNumber) const
{
    // Bepaalt de index van de encoder.
    uint8_t index = static_cast<uint8_t>(ElementType::ENCODER);

    // Controleert of het encodernummer geldig is.
    if (encoderNumber == 0 || encoderNumber > objects[index].size())
        return 0;

    return objects[index][encoderNumber - 1].maxMidiCCValue;
}

// Stelt het MIDI-kanaal in van een object.
bool Config::setMidiChannel(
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

    // Controleert of het MIDI-kanaal geldig is (1-16).
    if (value < 1 || value > 16)
        return false;

    // Slaat het MIDI-kanaal op bij het overeenkomstige object.
    objects[index][objectNumber - 1].midiChannel = value;

    return true;
}

// Geeft het MIDI-kanaal van een object terug.
std::optional<uint8_t> Config::getMidiChannel(
    ElementType type,
    uint8_t objectNumber) const
{
    // Bepaalt de index van het elementtype.
    uint8_t index = static_cast<uint8_t>(type);

    // Controleert of het elementtype geldig is.
    if (index >= objects.size())
        return std::nullopt;

    // Controleert of het objectnummer geldig is.
    if (objectNumber == 0 || objectNumber > objects[index].size())
        return std::nullopt;

    // Geeft het MIDI-kanaal terug.
    return objects[index][objectNumber - 1].midiChannel;
}

// Stelt het aantal actieve banken in.
bool Config::setBankCount(uint8_t bankCount)
{
    // Controleert of het aantal banken geldig is.
    if (bankCount > 8)
        return false;

    uint8_t buttonIndex = static_cast<uint8_t>(ElementType::BUTTON);

    // Controleert of bestaande BANK_CHANGE-buttons geldig blijven.
    for (uint8_t i = 64; i < 72; i++)
    {
        const ObjectConfig& button = objects[buttonIndex][i];

        // Bank Change is niet mogelijk met één of nul banken.
        if (bankCount <= 1 &&
            button.buttonFunction == ButtonFunction::BANK_CHANGE)
            return false;

        // Controleert of de doelbank nog bestaat.
        if (button.buttonFunction == ButtonFunction::BANK_CHANGE &&
            button.targetBank.has_value() &&
            button.targetBank.value() > bankCount)
            return false;
    }

    // Slaat het aantal actieve banken op.
    this->bankCount = bankCount;

    return true;
}

// Geeft het aantal actieve banken terug.
uint8_t Config::getBankCount() const
{
    return bankCount;
}

// Activeert of deactiveert een encoder binnen een bank.
bool Config::setEncoderActive(
    uint8_t bankNumber,
    uint8_t encoderPosition,
    bool active)
{
    // Controleert of het banknummer geldig is.
    if (bankNumber == 0 || bankNumber > bankCount)
        return false;

    // Controleert of de encoderpositie geldig is.
    if (encoderPosition == 0 || encoderPosition > 8)
        return false;

    // Slaat de actieve status op.
    encoderActive[bankNumber - 1][encoderPosition - 1] = active;

    return true;
}

// Controleert of een encoder actief is binnen een bank.
bool Config::isEncoderActive(
    uint8_t bankNumber,
    uint8_t encoderPosition) const
{
    // Controleert of het banknummer geldig is.
    if (bankNumber == 0 || bankNumber > bankCount)
        return false;

    // Controleert of de encoderpositie geldig is.
    if (encoderPosition == 0 || encoderPosition > 8)
        return false;

    return encoderActive[bankNumber - 1][encoderPosition - 1];
}

// BUTTON CONFIGURATIE

// Stelt de functie van een button in.
bool Config::setButtonFunction(uint8_t buttonNumber, ButtonFunction function)
{
    uint8_t index = static_cast<uint8_t>(ElementType::BUTTON);

    // Controleert of het buttonnummer geldig is.
    if (buttonNumber == 0 || buttonNumber > objects[index].size())
        return false;

    ObjectConfig& button = objects[index][buttonNumber - 1];

    // Controleert of de button eerst een MIDI Note heeft gekregen.
    if (!button.midiNote.has_value())
        return false;

    // Controleert of de functie geldig is.
    switch (function)
    {
    case ButtonFunction::NOTE:
    case ButtonFunction::ENCODER_RESET:
    case ButtonFunction::BANK_RESET:
        break;

    case ButtonFunction::BANK_CHANGE:
        // Alleen buttons 65 tot 72 kunnen van bank wisselen.
        if (buttonNumber < 65 || buttonNumber > 72)
            return false;

        // Bank Change is niet nodig wanneer er maar één bank is.
        if (bankCount <= 1)
            return false;

        break;

    default:
        return false;
    }

    // Controleert of de functie daadwerkelijk verandert.
    bool functionChanged = button.buttonFunction != function;

    // Slaat de buttonfunctie op.
    button.buttonFunction = function;

    // Reset- en bankfuncties zijn altijd Momentary.
    if (function != ButtonFunction::NOTE)
        button.buttonMode = ButtonMode::MOMENTARY;

    // Verwijdert oude doelinstellingen bij een functiewijziging.
    if (functionChanged)
    {
        // Buttons 1 tot 64 behouden hun vaste encoderkoppeling.
        if (buttonNumber >= 65 && function != ButtonFunction::ENCODER_RESET)
            button.targetEncoder = std::nullopt;

        // Alleen BANK_CHANGE gebruikt een bankdoel.
        if (function != ButtonFunction::BANK_CHANGE)
            button.targetBank = std::nullopt;
    }

    return true;
}

// Geeft de functie van een button terug.
std::optional<ButtonFunction> Config::getButtonFunction(uint8_t buttonNumber) const
{
    uint8_t index = static_cast<uint8_t>(ElementType::BUTTON);

    // Controleert of het buttonnummer geldig is.
    if (buttonNumber == 0 || buttonNumber > objects[index].size())
        return std::nullopt;

    return objects[index][buttonNumber - 1].buttonFunction;
}

// Stelt de modus van een button in.
bool Config::setButtonMode(uint8_t buttonNumber, ButtonMode mode)
{
    uint8_t index = static_cast<uint8_t>(ElementType::BUTTON);

    // Controleert of het buttonnummer geldig is.
    if (buttonNumber == 0 || buttonNumber > objects[index].size())
        return false;

    ObjectConfig& button = objects[index][buttonNumber - 1];

    // Controleert of de button eerst een MIDI Note heeft gekregen.
    if (!button.midiNote.has_value())
        return false;

    // Controleert of de button de functie NOTE heeft.
    if (button.buttonFunction != ButtonFunction::NOTE)
        return false;

    // Controleert of de modus geldig is.
    if (mode != ButtonMode::MOMENTARY && mode != ButtonMode::ON_OFF)
        return false;

    // Slaat de buttonmodus op.
    button.buttonMode = mode;

    return true;
}

// Geeft de modus van een button terug.
std::optional<ButtonMode> Config::getButtonMode(uint8_t buttonNumber) const
{
    uint8_t index = static_cast<uint8_t>(ElementType::BUTTON);

    // Controleert of het buttonnummer geldig is.
    if (buttonNumber == 0 || buttonNumber > objects[index].size())
        return std::nullopt;

    return objects[index][buttonNumber - 1].buttonMode;
}

// Stelt de encoder in die door een button gereset wordt.
bool Config::setButtonTargetEncoder(uint8_t buttonNumber, uint8_t encoderNumber)
{
    uint8_t buttonIndex = static_cast<uint8_t>(ElementType::BUTTON);
    uint8_t encoderIndex = static_cast<uint8_t>(ElementType::ENCODER);

    // Controleert of het buttonnummer geldig is.
    if (buttonNumber < 65 || buttonNumber > 73)
        return false;

    // Controleert of de encoder bestaat.
    if (encoderNumber == 0 || encoderNumber > objects[encoderIndex].size())
        return false;

    ObjectConfig& button = objects[buttonIndex][buttonNumber - 1];

    // Controleert of de button eerst een MIDI Note heeft gekregen.
    if (!button.midiNote.has_value())
        return false;

    // Controleert of de button de functie ENCODER_RESET heeft.
    if (button.buttonFunction != ButtonFunction::ENCODER_RESET)
        return false;

    // Slaat de doelencoder op.
    button.targetEncoder = encoderNumber;

    return true;
}

// Geeft de encoder terug die door een button gereset wordt.
std::optional<uint8_t> Config::getButtonTargetEncoder(uint8_t buttonNumber) const
{
    uint8_t index = static_cast<uint8_t>(ElementType::BUTTON);

    // Controleert of het buttonnummer geldig is.
    if (buttonNumber == 0 || buttonNumber > objects[index].size())
        return std::nullopt;

    return objects[index][buttonNumber - 1].targetEncoder;
}

// Stelt de bank in waarnaar een button schakelt.
bool Config::setButtonTargetBank(uint8_t buttonNumber, uint8_t bankNumber)
{
    uint8_t index = static_cast<uint8_t>(ElementType::BUTTON);

    // Controleert of het buttonnummer geldig is.
    if (buttonNumber < 65 || buttonNumber > 72)
        return false;

    // Controleert of de bank bestaat.
    if (bankNumber == 0 || bankNumber > bankCount)
        return false;

    ObjectConfig& button = objects[index][buttonNumber - 1];

    // Controleert of de button eerst een MIDI Note heeft gekregen.
    if (!button.midiNote.has_value())
        return false;

    // Controleert of de button de functie BANK_CHANGE heeft.
    if (button.buttonFunction != ButtonFunction::BANK_CHANGE)
        return false;

    // Controleert of een andere button deze bank al bedient.
    for (uint8_t i = 64; i < 72; i++)
    {
        if (i != buttonNumber - 1 &&
            objects[index][i].targetBank == bankNumber)
            return false;
    }

    // Slaat de doelbank op.
    button.targetBank = bankNumber;

    return true;
}

// Geeft de bank terug waarnaar een button schakelt.
std::optional<uint8_t> Config::getButtonTargetBank(uint8_t buttonNumber) const
{
    uint8_t index = static_cast<uint8_t>(ElementType::BUTTON);

    // Controleert of het buttonnummer geldig is.
    if (buttonNumber == 0 || buttonNumber > objects[index].size())
        return std::nullopt;

    return objects[index][buttonNumber - 1].targetBank;
}