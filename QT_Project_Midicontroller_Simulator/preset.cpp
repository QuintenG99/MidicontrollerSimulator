#include "preset.h"
#include "midilimits.h"
#include "presetexception.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QFile>
#include <QFileInfo>
#include <QDir>

#include <limits>

namespace Presets
{
using namespace Configuration;
using namespace Midi;

namespace
{

// ============================================================
// HULPFUNCTIES VOOR JSON
// ============================================================

QJsonValue optionalToJson(const std::optional<uint8_t>& value)
{
    if (!value.has_value())
        return QJsonValue(QJsonValue::Null);

    return QJsonValue(static_cast<int>(*value));
}

bool jsonToOptionalUint8(const QJsonValue& value,
                         std::optional<uint8_t>& result)
{
    if (value.isNull())
    {
        result = std::nullopt;
        return true;
    }

    if (!value.isDouble())
        return false;

    double number = value.toDouble();

    if (number < 0 || number > 255 ||
        number != static_cast<int>(number))
        return false;

    result = static_cast<uint8_t>(number);

    return true;
}

// ============================================================
// KLEUR OMZETTEN VAN EN NAAR JSON
// ============================================================

QJsonValue colorToJson(const std::optional<Color>& color)
{
    if (!color.has_value())
        return QJsonValue(QJsonValue::Null);

    QJsonObject object;

    object["red"] = static_cast<int>(color->red);
    object["green"] = static_cast<int>(color->green);
    object["blue"] = static_cast<int>(color->blue);

    return object;
}

bool jsonToColor(const QJsonValue& value,
                 std::optional<Color>& color)
{
    if (value.isNull())
    {
        color = std::nullopt;
        return true;
    }

    if (!value.isObject())
        return false;

    QJsonObject object = value.toObject();

    if (!object["red"].isDouble() ||
        !object["green"].isDouble() ||
        !object["blue"].isDouble())
        return false;

    int red = object["red"].toInt(-1);
    int green = object["green"].toInt(-1);
    int blue = object["blue"].toInt(-1);

    if (red < 0 || red > 255 ||
        green < 0 || green > 255 ||
        blue < 0 || blue > 255)
        return false;

    color = Color{
        static_cast<uint8_t>(red),
        static_cast<uint8_t>(green),
        static_cast<uint8_t>(blue)
    };

    return true;
}

// ============================================================
// JSON-WAARDEN CONTROLEREN
// ============================================================

// Vereiste 43: 2 useful (modern) call-by-references
// Het getal komt via result bij de aanroeper terecht, de return-waarde zegt of de JSON geldig was.
// Zo wordt een fout in een presetbestand ontdekt in plaats van stil als 0 gelezen.
bool jsonToUint8(const QJsonValue& value, uint8_t& result)
{
    if (!value.isDouble())
        return false;

    double number = value.toDouble();

    if (number < 0 || number > 255 ||
        number != static_cast<int>(number))
        return false;

    result = static_cast<uint8_t>(number);

    return true;
}

bool jsonToUint16(const QJsonValue& value, uint16_t& result)
{
    if (!value.isDouble())
        return false;

    double number = value.toDouble();

    if (number < 0 ||
        number > std::numeric_limits<uint16_t>::max() ||
        number != static_cast<int>(number))
        return false;

    result = static_cast<uint16_t>(number);

    return true;
}

bool jsonToBool(const QJsonValue& value, bool& result)
{
    if (!value.isBool())
        return false;

    result = value.toBool();

    return true;
}

// ============================================================
// MIDI CONTROLEREN
// ============================================================

// De owner is het deel van de preset dat gelezen wordt, bijvoorbeeld "Button 3"
void checkMidiNumber(const std::optional<uint8_t>& number, const std::string& owner)
{
    if (number.has_value() && !isValidMidiValue(*number))
    {
        throw PresetException(
            owner + ": MIDI number " + std::to_string(*number) +
            " is higher than 127."
            );
    }
}

void checkMidiChannel(uint8_t channel, const std::string& owner)
{
    if (!isValidMidiChannel(channel))
    {
        throw PresetException(
            owner + ": MIDI channel " + std::to_string(channel) +
            " is not between 1 and 16."
            );
    }
}

std::string encoderText(uint8_t bank, uint8_t position)
{
    return "Bank " + std::to_string(bank) +
           ", encoder " + std::to_string(position);
}

std::string buttonText(uint8_t buttonNumber)
{
    if (buttonNumber == 73)
        return "Multifunctional button";

    return "Button " + std::to_string(buttonNumber - 64);
}

// ============================================================
// ENUMS OMZETTEN VAN EN NAAR JSON
// ============================================================

bool jsonToButtonFunction(const QJsonValue& value,
                          ButtonFunction& result)
{
    uint8_t number;

    if (!jsonToUint8(value, number))
        return false;

    if (number > static_cast<uint8_t>(ButtonFunction::BANK_CHANGE))
        return false;

    result = static_cast<ButtonFunction>(number);

    return true;
}

bool jsonToButtonMode(const QJsonValue& value,
                      ButtonMode& result)
{
    uint8_t number;

    if (!jsonToUint8(value, number))
        return false;

    if (number > static_cast<uint8_t>(ButtonMode::ON_OFF))
        return false;

    result = static_cast<ButtonMode>(number);

    return true;
}

// ============================================================
// ID CONTROLEREN
// ============================================================

bool validateID(const QJsonValue& value,
                uint16_t expectedID)
{
    uint16_t receivedID;

    if (!jsonToUint16(value, receivedID))
        return false;

    return receivedID == expectedID;
}

// ============================================================
// ENCODERKNOP OMZETTEN VAN EN NAAR JSON
// ============================================================

QJsonObject encoderButtonToJson(const EncoderButtonConfig& button)
{
    QJsonObject object;

    object["id"] = static_cast<int>(button.id);
    object["active"] = button.active;
    object["name"] = QString::fromStdString(button.name);

    object["midiNote"] = optionalToJson(button.midiNote);

    object["function"] = static_cast<int>(button.function);
    object["mode"] = static_cast<int>(button.mode);

    return object;
}

bool jsonToEncoderButton(const QJsonObject& object,
                         Config& config,
                         uint8_t bank,
                         uint8_t position)
{
    const EncoderButtonConfig* original =
        config.getEncoderButton(bank, position);

    if (original == nullptr)
        return false;

    if (!validateID(object["id"], original->id))
        return false;

    bool active;
    bool valid;

    if (!jsonToBool(object["active"], active))
        return false;

    if (!object["name"].isString())
        return false;

    std::string name = object["name"].toString().toStdString();

    std::optional<uint8_t> midiNote;

    if (!jsonToOptionalUint8(object["midiNote"], midiNote))
        return false;

    checkMidiNumber(midiNote, encoderText(bank, position) + ", button");

    ButtonFunction function;

    if (!jsonToButtonFunction(object["function"], function))
        return false;

    ButtonMode mode;

    if (!jsonToButtonMode(object["mode"], mode))
        return false;

    valid = config.setEncoderButtonActive(bank, position, active);

    if (!valid)
        return false;

    valid = config.setEncoderButtonName(bank, position, name);

    if (!valid)
        return false;

    valid = config.setEncoderButtonMidiNote(bank, position, midiNote);

    if (!valid)
        return false;

    valid = config.setEncoderButtonFunction(bank, position, function);

    if (!valid)
        return false;

    valid = config.setEncoderButtonMode(bank, position, mode);

    return valid;
}

// ============================================================
// ENCODER OMZETTEN VAN EN NAAR JSON
// ============================================================

QJsonObject encoderToJson(const EncoderConfig& encoder)
{
    QJsonObject object;

    object["id"] = static_cast<int>(encoder.id);
    object["name"] = QString::fromStdString(encoder.name);

    object["midiChannel"] = optionalToJson(encoder.midiChannel);
    object["midiNote"] = optionalToJson(encoder.midiNote);

    object["minMidiCCValue"] = static_cast<int>(encoder.minMidiCCValue);
    object["maxMidiCCValue"] = static_cast<int>(encoder.maxMidiCCValue);

    object["ledColor"] = colorToJson(encoder.ledColor);

    object["button"] = encoderButtonToJson(encoder.button);

    return object;
}

bool jsonToEncoder(const QJsonObject& object,
                   Config& config,
                   const IDManager& idManager,
                   uint8_t bank,
                   uint8_t position)
{
    const EncoderConfig* original =
        config.getEncoder(bank, position);

    if (original == nullptr)
        return false;

    uint8_t encoderNumber = ((bank - 1) * 8) + position;

    uint16_t expectedID =
        idManager.getID(ElementType::ENCODER, encoderNumber);

    if (!validateID(object["id"], expectedID))
        return false;

    if (!object["name"].isString())
        return false;

    std::string name = object["name"].toString().toStdString();

    std::optional<uint8_t> midiChannel;
    std::optional<uint8_t> midiNote;

    if (!jsonToOptionalUint8(object["midiChannel"], midiChannel))
        return false;

    if (!jsonToOptionalUint8(object["midiNote"], midiNote))
        return false;

    if (midiChannel.has_value())
        checkMidiChannel(*midiChannel, encoderText(bank, position));

    checkMidiNumber(midiNote, encoderText(bank, position));

    uint8_t minValue;
    uint8_t maxValue;

    if (!jsonToUint8(object["minMidiCCValue"], minValue))
        return false;

    if (!jsonToUint8(object["maxMidiCCValue"], maxValue))
        return false;

    std::optional<Color> ledColor;

    if (!jsonToColor(object["ledColor"], ledColor))
        return false;

    if (!object["button"].isObject())
        return false;

    if (!config.setEncoderName(bank, position, name))
        return false;

    if (!config.setEncoderMidiChannel(bank, position, midiChannel))
        return false;

    if (!config.setEncoderMidiNote(bank, position, midiNote))
        return false;

    if (!config.setEncoderMidiCCRange(bank, position, minValue, maxValue))
        return false;

    if (!config.setEncoderLedColor(bank, position, ledColor))
        return false;

    return jsonToEncoderButton(
        object["button"].toObject(),
        config,
        bank,
        position
        );
}

// ============================================================
// BANK OMZETTEN VAN EN NAAR JSON
// ============================================================

QJsonObject bankToJson(const BankConfig& bank)
{
    QJsonObject object;

    object["id"] = static_cast<int>(bank.id);
    object["name"] = QString::fromStdString(bank.name);

    object["ledColor"] = colorToJson(bank.ledColor);

    QJsonArray activeEncoders;

    for (bool active : bank.activeEncoders)
        activeEncoders.append(active);

    object["activeEncoders"] = activeEncoders;

    QJsonArray encoders;

    // Vereiste 38: at least 4 useful const references for variables
    // Bij het bewaren worden per bank 8 encoders gelezen, elk met naam, kleur en knopinstellingen.
    // Met const& worden ze rechtstreeks gelezen in plaats van eerst gekopieerd.
    for (const EncoderConfig& encoder : bank.encoders)
        encoders.append(encoderToJson(encoder));

    object["encoders"] = encoders;

    return object;
}

bool jsonToBank(const QJsonObject& object,
                Config& config,
                const IDManager& idManager,
                uint8_t bankNumber)
{
    const BankConfig* original = config.getBank(bankNumber);

    if (original == nullptr)
        return false;

    uint16_t expectedID =
        idManager.getID(ElementType::BANK, bankNumber);

    if (!validateID(object["id"], expectedID))
        return false;

    if (!object["name"].isString())
        return false;

    std::string name = object["name"].toString().toStdString();

    std::optional<Color> ledColor;

    if (!jsonToColor(object["ledColor"], ledColor))
        return false;

    if (!object["activeEncoders"].isArray())
        return false;

    QJsonArray activeEncoders = object["activeEncoders"].toArray();

    if (activeEncoders.size() != 8)
        return false;

    if (!object["encoders"].isArray())
        return false;

    QJsonArray encoders = object["encoders"].toArray();

    if (encoders.size() != 8)
        return false;

    if (!config.setBankName(bankNumber, name))
        return false;

    if (!config.setBankLedColor(bankNumber, ledColor))
        return false;

    for (uint8_t i = 0; i < 8; i++)
    {
        bool active;

        if (!jsonToBool(activeEncoders[i], active))
            return false;

        if (!config.setEncoderActive(bankNumber, i + 1, active))
            return false;
    }

    for (uint8_t i = 0; i < 8; i++)
    {
        if (!encoders[i].isObject())
            return false;

        if (!jsonToEncoder(
                encoders[i].toObject(),
                config,
                idManager,
                bankNumber,
                i + 1))
            return false;
    }

    return true;
}

// ============================================================
// ALGEMENE KNOP OMZETTEN VAN EN NAAR JSON
// ============================================================

QJsonObject buttonToJson(const ButtonConfig& button)
{
    QJsonObject object;

    object["id"] = static_cast<int>(button.id);

    object["name"] = QString::fromStdString(button.name);

    object["active"] = button.active;

    object["midiChannel"] = static_cast<int>(button.midiChannel);

    object["midiNote"] = optionalToJson(button.midiNote);

    object["function"] = static_cast<int>(button.function);

    object["mode"] = static_cast<int>(button.mode);

    object["targetBank"] = optionalToJson(button.targetBank);

    object["resetCurrentBank"] = button.resetCurrentBank;

    object["resetAllBanks"] = button.resetAllBanks;

    QJsonArray resetBanks;

    for (bool reset : button.resetBanks)
        resetBanks.append(reset);

    object["resetBanks"] = resetBanks;

    return object;
}

bool jsonToButton(const QJsonObject& object,
                  Config& config,
                  uint8_t buttonNumber)
{
    const ButtonConfig* original =
        config.getButton(buttonNumber);

    if (original == nullptr)
        return false;

    if (!validateID(object["id"], original->id))
        return false;

    if (!object["name"].isString())
        return false;

    std::string name = object["name"].toString().toStdString();

    bool active;

    if (!jsonToBool(object["active"], active))
        return false;

    std::optional<uint8_t> midiNote;

    if (!jsonToOptionalUint8(object["midiNote"], midiNote))
        return false;

    checkMidiNumber(midiNote, buttonText(buttonNumber));

    ButtonFunction function;

    if (!jsonToButtonFunction(object["function"], function))
        return false;

    ButtonMode mode;

    if (!jsonToButtonMode(object["mode"], mode))
        return false;

    std::optional<uint8_t> targetBank;

    if (!jsonToOptionalUint8(object["targetBank"], targetBank))
        return false;

    bool resetCurrentBank;
    bool resetAllBanks;

    if (!jsonToBool(object["resetCurrentBank"], resetCurrentBank))
        return false;

    if (!jsonToBool(object["resetAllBanks"], resetAllBanks))
        return false;

    if (!object["resetBanks"].isArray())
        return false;

    QJsonArray resetBanksJson = object["resetBanks"].toArray();

    if (resetBanksJson.size() != 8)
        return false;

    std::array<bool, 8> resetBanks{};

    for (uint8_t i = 0; i < 8; i++)
    {
        if (!jsonToBool(resetBanksJson[i], resetBanks[i]))
            return false;
    }

    if (!config.setButtonActive(buttonNumber, active))
        return false;

    if (!config.setButtonName(buttonNumber, name))
        return false;

    // Oudere presets hebben geen kanaal voor de knoppen. Die houden kanaal 1.
    if (object.contains("midiChannel"))
    {
        uint8_t midiChannel;

        if (!jsonToUint8(object["midiChannel"], midiChannel))
            return false;

        checkMidiChannel(midiChannel, buttonText(buttonNumber));

        if (!config.setButtonMidiChannel(buttonNumber, midiChannel))
            return false;
    }

    if (!config.setButtonMidiNote(buttonNumber, midiNote))
        return false;

    if (!config.setButtonFunction(buttonNumber, function))
        return false;

    if (!config.setButtonMode(buttonNumber, mode))
        return false;

    if (buttonNumber != 73)
    {
        if (!config.setButtonTargetBank(buttonNumber, targetBank))
            return false;
    }
    else if (targetBank.has_value())
    {
        return false;
    }

    if (buttonNumber == 73)
    {
        if (!config.setButtonResetCurrentBank(resetCurrentBank))
            return false;

        if (!config.setButtonResetAllBanks(resetAllBanks))
            return false;

        if (!config.setButtonResetBanks(resetBanks))
            return false;
    }
    else
    {
        if (resetCurrentBank || resetAllBanks)
            return false;

        for (bool reset : resetBanks)
        {
            if (reset)
                return false;
        }
    }

    return true;
}

}

// ============================================================
// CONSTRUCTOR
// ============================================================

Preset::Preset(const Config& config, const IDManager& idManager)
    : configuration(config),
    lcdID(idManager.getID(ElementType::LCD, 1))
{
}

// ============================================================
// TOEGANG TOT DE CONFIGURATIE
// ============================================================

const Config& Preset::getConfiguration() const
{
    return configuration;
}

// ============================================================
// TOEGANG TOT DE LCD
// ============================================================

uint16_t Preset::getLcdID() const
{
    return lcdID;
}

// ============================================================
// OMZETTEN NAAR JSON
// ============================================================

QJsonObject Preset::toJson(uint16_t presetID,
                           const std::string& presetName) const
{
    QJsonObject root;

    // Metadata
    QJsonObject metadata;

    metadata["id"] = static_cast<int>(presetID);
    metadata["name"] = QString::fromStdString(presetName);
    metadata["version"] = 1;

    root["metadata"] = metadata;

    // Configuratie
    QJsonObject configObject;

    // LCD
    QJsonObject lcdObject;

    lcdObject["id"] = static_cast<int>(lcdID);

    configObject["lcd"] = lcdObject;

    // Aantal banken
    uint8_t bankCount = configuration.getBankCount();

    configObject["bankCount"] = static_cast<int>(bankCount);

    // Banken
    QJsonArray banks;

    for (uint8_t bankNumber = 1;
         bankNumber <= bankCount;
         bankNumber++)
    {
        const BankConfig* bank = configuration.getBank(bankNumber);

        if (bank == nullptr)
            continue;

        banks.append(bankToJson(*bank));
    }

    configObject["banks"] = banks;

    // Algemene knoppen
    QJsonArray buttons;

    for (uint8_t buttonNumber = 65; buttonNumber <= 73; buttonNumber++)
    {
        const ButtonConfig* button =
            configuration.getButton(buttonNumber);

        buttons.append(buttonToJson(*button));
    }

    configObject["buttons"] = buttons;

    root["configuration"] = configObject;

    return root;
}

// ============================================================
// LEZEN UIT JSON
// ============================================================

Preset Preset::fromJson(
    const QJsonObject& json,
    const IDManager& idManager,
    uint16_t* presetID,
    std::string* presetName)
{
    if (!json["metadata"].isObject() ||
        !json["configuration"].isObject())
        throw PresetException("The preset has no metadata or configuration.");

    QJsonObject metadata = json["metadata"].toObject();

    uint16_t receivedID;

    if (!jsonToUint16(metadata["id"], receivedID))
        throw PresetException("The preset has no valid ID.");

    if (!metadata["name"].isString())
        throw PresetException("The preset has no name.");

    if (!metadata["version"].isDouble() ||
        metadata["version"].toInt() != 1)
        throw PresetException("This preset version is not supported.");

    std::string receivedName =
        metadata["name"].toString().toStdString();

    QJsonObject configObject =
        json["configuration"].toObject();

    // ========================================================
    // LCD CONTROLEREN
    // ========================================================

    if (!configObject["lcd"].isObject())
        throw PresetException("The LCD settings are missing.");

    QJsonObject lcdObject = configObject["lcd"].toObject();

    uint16_t receivedLcdID;

    if (!jsonToUint16(lcdObject["id"], receivedLcdID))
        throw PresetException("The LCD has no valid ID.");

    uint16_t expectedLcdID =
        idManager.getID(ElementType::LCD, 1);

    if (receivedLcdID != expectedLcdID)
        throw PresetException("The LCD has a wrong ID.");

    // ========================================================
    // CONFIGURATIE MAKEN
    // ========================================================

    Config config(idManager);

    // Aantal banken
    uint8_t bankCount;

    if (!jsonToUint8(configObject["bankCount"], bankCount))
        throw PresetException("The number of banks is not valid.");

    if (bankCount > 8)
        throw PresetException("A preset can have 8 banks at most.");

    if (!config.setBankCount(bankCount))
        throw PresetException("The number of banks is not valid.");

    // ========================================================
    // BANKEN
    // ========================================================

    if (!configObject["banks"].isArray())
        throw PresetException("The banks are missing.");

    QJsonArray banks = configObject["banks"].toArray();

    // Het aantal banken moet overeenkomen met bankCount.
    if (banks.size() != bankCount)
        throw PresetException("The number of banks does not match the list of banks.");

    for (uint8_t i = 0; i < bankCount; i++)
    {
        if (!banks[i].isObject())
            throw PresetException("Bank " + std::to_string(i + 1) + " is not valid.");

        if (!jsonToBank(
                banks[i].toObject(),
                config,
                idManager,
                i + 1))
            throw PresetException("Bank " + std::to_string(i + 1) + " contains invalid settings.");
    }

    // ========================================================
    // ALGEMENE KNOPPEN
    // ========================================================

    if (!configObject["buttons"].isArray())
        throw PresetException("The buttons are missing.");

    QJsonArray buttons = configObject["buttons"].toArray();

    if (buttons.size() != 9)
        throw PresetException("A preset must have 9 buttons.");

    for (uint8_t i = 0; i < 9; i++)
    {
        if (!buttons[i].isObject())
            throw PresetException(buttonText(i + 65) + " is not valid.");

        if (!jsonToButton(
                buttons[i].toObject(),
                config,
                i + 65))
            throw PresetException(buttonText(i + 65) + " contains invalid settings.");
    }

    // ========================================================
    // METADATA TERUGGEVEN
    // ========================================================

    if (presetID != nullptr)
        *presetID = receivedID;

    if (presetName != nullptr)
        *presetName = receivedName;

    return Preset(config, idManager);
}

// ============================================================
// OPSLAAN IN EEN BESTAND
// ============================================================

// Vereiste 47: useful usage of (modern) file-I/O
// De preset wordt als JSON-bestand bewaard, zodat de instellingen er na het afsluiten nog zijn.
// QFile sluit het bestand ook vanzelf als de functie vroeger stopt, en lukt openen niet, dan krijgt de aanroeper false.
bool Preset::saveToFile(const QString& filePath,
                        uint16_t presetID,
                        const std::string& presetName) const
{
    if (filePath.isEmpty() || presetName.empty())
        return false;

    QJsonObject json = toJson(presetID, presetName);

    QJsonDocument document(json);

    QFile file(filePath);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;

    qint64 bytesWritten =
        file.write(document.toJson(QJsonDocument::Indented));

    file.close();

    return bytesWritten >= 0;
}

// ============================================================
// LADEN UIT EEN BESTAND
// ============================================================

// Vereiste 48: useful exception handling
// Een beschadigd presetbestand kan op tientallen plaatsen fout zijn, diep in de JSON. Met throw komt de precieze reden,
// bijvoorbeeld "Button 3: MIDI channel 20 is not between 1 and 16.", in één keer bij runCommand(), die ze aan de gebruiker toont.
// Met alleen true/false zou elke tussenliggende functie die reden zelf moeten doorgeven.
Preset Preset::loadFromFile(
    const QString& filePath,
    const IDManager& idManager,
    uint16_t* presetID,
    std::string* presetName)
{
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly))
        throw PresetException("The file could not be opened.");

    QByteArray data = file.readAll();

    file.close();

    QJsonParseError error;

    QJsonDocument document =
        QJsonDocument::fromJson(data, &error);

    if (error.error != QJsonParseError::NoError)
        throw PresetException("The file is damaged: " + error.errorString().toStdString() + ".");

    if (!document.isObject())
        throw PresetException("The file does not contain a preset.");

    return fromJson(
        document.object(),
        idManager,
        presetID,
        presetName
        );
}
} // namespace Presets
