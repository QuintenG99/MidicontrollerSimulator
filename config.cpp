#include "config.h"

    // OBJECT OPHALEN

    // Geeft een object terug op basis van elementtype en objectnummer.
    ObjectConfig* Config::getObject(ElementType type, uint8_t objectNumber)
{
    uint8_t index = static_cast<uint8_t>(type);

    if (index >= objects.size() ||
        objectNumber == 0 ||
        objectNumber > objects[index].size())
        return nullptr;

    return &objects[index][objectNumber - 1];
}

// Geeft een object terug op basis van elementtype en objectnummer (const).
const ObjectConfig* Config::getObject(ElementType type, uint8_t objectNumber) const
{
    uint8_t index = static_cast<uint8_t>(type);

    if (index >= objects.size() ||
        objectNumber == 0 ||
        objectNumber > objects[index].size())
        return nullptr;

    return &objects[index][objectNumber - 1];
}


// VALIDATIE

// Controleert of het buttonnummer geldig is.
bool Config::isValidButtonNumber(uint8_t buttonNumber) const
{
    return getObject(ElementType::BUTTON, buttonNumber) != nullptr;
}

// Controleert of een button een bepaalde functie mag gebruiken.
bool Config::isValidButtonFunction(
    uint8_t buttonNumber,
    ButtonFunction function) const
{
    if (!isValidButtonNumber(buttonNumber))
        return false;

    switch (function)
    {
    case ButtonFunction::NOTE:
    case ButtonFunction::ENCODER_RESET:
    case ButtonFunction::BANK_RESET:
        return true;

    case ButtonFunction::BANK_CHANGE:
        return buttonNumber >= 65 && buttonNumber <= 72 && bankCount > 1;

    default:
        return false;
    }
}

// Controleert of een button een MIDI Note heeft ingesteld.
bool Config::hasMidiNote(uint8_t buttonNumber) const
{
    const ObjectConfig* button = getObject(ElementType::BUTTON, buttonNumber);

    return button != nullptr && button->midiNote.has_value();
}

// Controleert of het banknummer geldig is.
bool Config::isValidBankNumber(uint8_t bankNumber) const
{
    return bankNumber > 0 && bankNumber <= bankCount;
}

// Controleert of de encoderpositie geldig is.
bool Config::isValidEncoderPosition(uint8_t encoderPosition) const
{
    return encoderPosition > 0 && encoderPosition <= 8;
}


// INITIALISATIE

// Initialiseert de configuratie.
Config::Config(const IDManager& idManager)
{
    initialize(idManager);
}

// Initialiseert alle objecten met hun standaardwaarden.
void Config::initialize(const IDManager& idManager)
{
    for (uint8_t i = 0; i < objects.size(); i++)
    {
        ElementType type = static_cast<ElementType>(i);
        uint8_t capacity = idManager.getMaxCapacity(type);

        for (uint8_t objectNumber = 1; objectNumber <= capacity; objectNumber++)
        {
            ObjectConfig object;

            object.id = idManager.getID(type, objectNumber);

            if (type != ElementType::LEDRING)
                object.name = "";

            if (type == ElementType::ENCODER)
                object.maxMidiCCValue = 127;

            objects[i].push_back(object);
        }
    }
}


// OBJECTEN OPHALEN

// Geeft de volledige lijst met objectconfiguraties terug.
const std::vector<ObjectConfig>& Config::getObjects(ElementType type) const
{
    uint8_t index = static_cast<uint8_t>(type);

    if (index >= objects.size())
    {
        static const std::vector<ObjectConfig> emptyObjects;
        return emptyObjects;
    }

    return objects[index];
}


// OBJECTCONFIG AANPASSEN

// Stelt de naam in van een object.
bool Config::setObjectName(ElementType type, uint8_t objectNumber, const std::string& name)
{
    if (type == ElementType::LEDRING)
        return false;

    ObjectConfig* object = getObject(type, objectNumber);

    if (object == nullptr)
        return false;

    object->name = name;
    return true;
}

// Geeft de naam van een object terug.
std::optional<std::string> Config::getObjectName(ElementType type, uint8_t objectNumber) const
{
    if (type == ElementType::LEDRING)
        return std::nullopt;

    const ObjectConfig* object = getObject(type, objectNumber);

    return object != nullptr ? object->name : std::nullopt;
}

// Stelt het MIDI Note-nummer in van een object.
bool Config::setMidiNote(ElementType type, uint8_t objectNumber, uint8_t value)
{
    if ((type != ElementType::ENCODER && type != ElementType::BUTTON) ||
        value > 127)
        return false;

    ObjectConfig* object = getObject(type, objectNumber);

    if (object == nullptr)
        return false;

    object->midiNote = value;
    return true;
}

// Geeft het MIDI Note-nummer van een object terug.
std::optional<uint8_t> Config::getMidiNote(ElementType type, uint8_t objectNumber) const
{
    if (type != ElementType::ENCODER && type != ElementType::BUTTON)
        return std::nullopt;

    const ObjectConfig* object = getObject(type, objectNumber);

    return object != nullptr ? object->midiNote : std::nullopt;
}


// MIDI CC RANGE CONFIGURATIE

// Stelt de minimale MIDI CC-waarde van een encoder in.
bool Config::setMinMidiCCValue(uint8_t encoderNumber, uint8_t value)
{
    ObjectConfig* encoder = getObject(ElementType::ENCODER, encoderNumber);

    if (encoder == nullptr || value > 127 || value > encoder->maxMidiCCValue)
        return false;

    encoder->minMidiCCValue = value;
    return true;
}

// Geeft de minimale MIDI CC-waarde van een encoder terug.
uint8_t Config::getMinMidiCCValue(uint8_t encoderNumber) const
{
    const ObjectConfig* encoder = getObject(ElementType::ENCODER, encoderNumber);

    return encoder != nullptr ? encoder->minMidiCCValue : 0;
}

// Stelt de maximale MIDI CC-waarde van een encoder in.
bool Config::setMaxMidiCCValue(uint8_t encoderNumber, uint8_t value)
{
    ObjectConfig* encoder = getObject(ElementType::ENCODER, encoderNumber);

    if (encoder == nullptr || value > 127 || value < encoder->minMidiCCValue)
        return false;

    encoder->maxMidiCCValue = value;
    return true;
}

// Geeft de maximale MIDI CC-waarde van een encoder terug.
uint8_t Config::getMaxMidiCCValue(uint8_t encoderNumber) const
{
    const ObjectConfig* encoder = getObject(ElementType::ENCODER, encoderNumber);

    return encoder != nullptr ? encoder->maxMidiCCValue : 0;
}


// MIDI CHANNEL CONFIGURATIE

// Stelt het MIDI-kanaal in van een object.
bool Config::setMidiChannel(ElementType type, uint8_t objectNumber, uint8_t value)
{
    if ((type != ElementType::ENCODER && type != ElementType::BUTTON) ||
        value < 1 || value > 16)
        return false;

    ObjectConfig* object = getObject(type, objectNumber);

    if (object == nullptr)
        return false;

    object->midiChannel = value;
    return true;
}

// Geeft het MIDI-kanaal van een object terug.
std::optional<uint8_t> Config::getMidiChannel(ElementType type, uint8_t objectNumber) const
{
    if (type != ElementType::ENCODER && type != ElementType::BUTTON)
        return std::nullopt;

    const ObjectConfig* object = getObject(type, objectNumber);

    return object != nullptr ? object->midiChannel : std::nullopt;
}


// BANK CONFIGURATIE

// Stelt het aantal actieve banken in.
bool Config::setBankCount(uint8_t bankCount)
{
    if (bankCount > 8)
        return false;

    for (uint8_t buttonNumber = 65; buttonNumber <= 72; buttonNumber++)
    {
        const ObjectConfig* button = getObject(ElementType::BUTTON, buttonNumber);

        if (button == nullptr)
            return false;

        if (button->buttonFunction == ButtonFunction::BANK_CHANGE)
        {
            if (bankCount <= 1 ||
                (button->targetBank.has_value() && button->targetBank.value() > bankCount))
                return false;
        }
    }

    this->bankCount = bankCount;
    return true;
}

// Geeft het aantal actieve banken terug.
uint8_t Config::getBankCount() const
{
    return bankCount;
}

// Activeert of deactiveert een encoder binnen een bank.
bool Config::setEncoderActive(uint8_t bankNumber, uint8_t encoderPosition, bool active)
{
    if (!isValidBankNumber(bankNumber) ||
        !isValidEncoderPosition(encoderPosition))
        return false;

    encoderActive[bankNumber - 1][encoderPosition - 1] = active;
    return true;
}

// Controleert of een encoder actief is binnen een bank.
bool Config::isEncoderActive(uint8_t bankNumber, uint8_t encoderPosition) const
{
    if (!isValidBankNumber(bankNumber) ||
        !isValidEncoderPosition(encoderPosition))
        return false;

    return encoderActive[bankNumber - 1][encoderPosition - 1];
}


// BUTTON CONFIGURATIE

// Stelt de functie van een button in.
bool Config::setButtonFunction(uint8_t buttonNumber, ButtonFunction function)
{
    if (!hasMidiNote(buttonNumber) ||
        !isValidButtonFunction(buttonNumber, function))
        return false;

    ObjectConfig* button = getObject(ElementType::BUTTON, buttonNumber);

    bool functionChanged = button->buttonFunction != function;
    button->buttonFunction = function;

    if (function != ButtonFunction::NOTE)
        button->buttonMode = ButtonMode::MOMENTARY;

    if (functionChanged)
    {
        if (buttonNumber >= 65 && function != ButtonFunction::ENCODER_RESET)
            button->targetEncoder = std::nullopt;

        if (function != ButtonFunction::BANK_CHANGE)
            button->targetBank = std::nullopt;
    }

    return true;
}

// Geeft de functie van een button terug.
std::optional<ButtonFunction> Config::getButtonFunction(uint8_t buttonNumber) const
{
    const ObjectConfig* button = getObject(ElementType::BUTTON, buttonNumber);

    return button != nullptr ? button->buttonFunction : std::nullopt;
}

// Stelt de modus van een button in.
bool Config::setButtonMode(uint8_t buttonNumber, ButtonMode mode)
{
    if (!hasMidiNote(buttonNumber))
        return false;

    ObjectConfig* button = getObject(ElementType::BUTTON, buttonNumber);

    if (button == nullptr ||
        button->buttonFunction != ButtonFunction::NOTE ||
        (mode != ButtonMode::MOMENTARY && mode != ButtonMode::ON_OFF))
        return false;

    button->buttonMode = mode;
    return true;
}

// Geeft de modus van een button terug.
std::optional<ButtonMode> Config::getButtonMode(uint8_t buttonNumber) const
{
    const ObjectConfig* button = getObject(ElementType::BUTTON, buttonNumber);

    return button != nullptr ? button->buttonMode : std::nullopt;
}

// Stelt de encoder in die door een button gereset wordt.
bool Config::setButtonTargetEncoder(uint8_t buttonNumber, uint8_t encoderNumber)
{
    if (buttonNumber < 65 || buttonNumber > 73)
        return false;

    ObjectConfig* button = getObject(ElementType::BUTTON, buttonNumber);

    if (button == nullptr ||
        getObject(ElementType::ENCODER, encoderNumber) == nullptr ||
        !button->midiNote.has_value() ||
        button->buttonFunction != ButtonFunction::ENCODER_RESET)
        return false;

    button->targetEncoder = encoderNumber;
    return true;
}

// Geeft de encoder terug die door een button gereset wordt.
std::optional<uint8_t> Config::getButtonTargetEncoder(uint8_t buttonNumber) const
{
    const ObjectConfig* button = getObject(ElementType::BUTTON, buttonNumber);

    return button != nullptr ? button->targetEncoder : std::nullopt;
}

// Stelt de bank in waarnaar een button schakelt.
bool Config::setButtonTargetBank(uint8_t buttonNumber, uint8_t bankNumber)
{
    if (buttonNumber < 65 || buttonNumber > 72 ||
        !isValidBankNumber(bankNumber))
        return false;

    ObjectConfig* button = getObject(ElementType::BUTTON, buttonNumber);

    if (button == nullptr ||
        !button->midiNote.has_value() ||
        button->buttonFunction != ButtonFunction::BANK_CHANGE)
        return false;

    for (uint8_t otherNumber = 65; otherNumber <= 72; otherNumber++)
    {
        if (otherNumber == buttonNumber)
            continue;

        const ObjectConfig* other = getObject(ElementType::BUTTON, otherNumber);

        if (other != nullptr && other->targetBank == bankNumber)
            return false;
    }

    button->targetBank = bankNumber;
    return true;
}

// Geeft de bank terug waarnaar een button schakelt.
std::optional<uint8_t> Config::getButtonTargetBank(uint8_t buttonNumber) const
{
    const ObjectConfig* button = getObject(ElementType::BUTTON, buttonNumber);

    return button != nullptr ? button->targetBank : std::nullopt;
}


// LEDRING CONFIGURATIE

// Stelt de individuele kleur van een LED-ring in.
bool Config::setLedringColor(
    uint8_t bankNumber,
    uint8_t encoderPosition,
    const Color& color)
{
    if (!isValidBankNumber(bankNumber) ||
        !isValidEncoderPosition(encoderPosition))
        return false;

    bankLedringColors[bankNumber - 1][encoderPosition - 1] = color;
    return true;
}

// Geeft de individuele kleur van een LED-ring terug.
std::optional<Color> Config::getLedringColor(
    uint8_t bankNumber,
    uint8_t encoderPosition) const
{
    if (!isValidBankNumber(bankNumber) ||
        !isValidEncoderPosition(encoderPosition))
        return std::nullopt;

    return bankLedringColors[bankNumber - 1][encoderPosition - 1];
}

// Stelt de kleur van een volledige bank in.
bool Config::setBankColor(uint8_t bankNumber, const Color& color)
{
    if (!isValidBankNumber(bankNumber))
        return false;

    bankColors[bankNumber - 1] = color;
    return true;
}

// Geeft de kleur van een volledige bank terug.
std::optional<Color> Config::getBankColor(uint8_t bankNumber) const
{
    if (!isValidBankNumber(bankNumber))
        return std::nullopt;

    return bankColors[bankNumber - 1];
}