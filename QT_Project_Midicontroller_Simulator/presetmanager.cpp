#include "presetmanager.h"
#include "presetexception.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>

namespace Presets
{
using namespace Configuration;

// ============================================================
// CONSTRUCTOR
// ============================================================

PresetManager::PresetManager(
    Config& configuration,
    const IDManager& idManager,
    const QString& presetDirectory
    )
    : configuration(configuration),
    idManager(idManager),
    presetDirectory(presetDirectory)
{
    initialize();
}

// ============================================================
// INITIALISATIE
// ============================================================

bool PresetManager::initialize()
{
    presets.clear();
    loadErrors.clear();

    // Maak de map als ze nog niet bestaat.
    QDir directory;

    if (!directory.exists(presetDirectory))
    {
        if (!directory.mkpath(presetDirectory))
            return false;
    }

    QDir presetFolder(presetDirectory);

    // Zoek JSON-bestanden.
    QStringList files = presetFolder.entryList(
        QStringList() << "*.json",
        QDir::Files,
        QDir::Name
        );

    QRegularExpression filePattern("^[0-9]+\\.json$");

    for (qsizetype i = 0; i < files.size(); ++i)
    {
        // Vereiste 38: at least 4 useful const references for variables
        // fileName is een leesbare naam voor de bestandsnaam in de lijst, zonder kopie te maken.
        // De naam wordt alleen gecontroleerd en mag niet veranderen, vandaar const.
        const QString& fileName = files.at(i);

        // Aanvaard alleen bestandsnamen die een nummer als ID hebben.
        if (!filePattern.match(fileName).hasMatch())
            continue;

        QString idString = QFileInfo(fileName).completeBaseName();

        bool conversionSuccessful;

        uint id = idString.toUInt(&conversionSuccessful);

        if (!conversionSuccessful ||
            id == 0 ||
            id > 65535)
            continue;

        uint16_t presetID = static_cast<uint16_t>(id);

        QString filePath = presetFolder.filePath(fileName);

        uint16_t loadedID = 0;
        std::string loadedName;

        // Controleer en laad de preset.
        // Eén beschadigd bestand mag het laden van de andere presets niet tegenhouden.
        try
        {
            Preset::loadFromFile(
                filePath,
                idManager,
                &loadedID,
                &loadedName
                );
        }
        catch (const PresetException& exception)
        {
            loadErrors.append(
                QString("%1: %2").arg(fileName, exception.what())
                );

            continue;
        }

        // Het ID in de bestandsnaam moet overeenkomen met het ID in de JSON.
        if (loadedID != presetID)
            continue;

        // Voorkom dubbele ID's.
        if (presets.find(presetID) != presets.end())
            continue;

        PresetInfo info;

        info.id = presetID;
        info.name = QString::fromStdString(loadedName);
        info.filePath = filePath;

        presets[presetID] = info;
    }

    return true;
}

// ============================================================
// BESTANDSPAD SAMENSTELLEN
// ============================================================

QString PresetManager::generateFilePath(uint16_t id) const
{
    QString fileName = QString("%1.json")
    .arg(id, 4, 10, QChar('0'));

    return QDir(presetDirectory).filePath(fileName);
}

// ============================================================
// VRIJ ID ZOEKEN
// ============================================================

uint16_t PresetManager::generateFreeID() const
{
    for (uint32_t id = 1; id <= 65535; id++)
    {
        uint16_t candidate = static_cast<uint16_t>(id);

        // Een beschadigde preset staat niet in de lijst, maar zijn bestand mag niet overschreven worden.
        if (presets.find(candidate) == presets.end() &&
            !QFile::exists(generateFilePath(candidate)))
        {
            return candidate;
        }
    }

    return 0;
}

uint16_t PresetManager::getNextFreeID() const
{
    return generateFreeID();
}

// ============================================================
// PRESET OPSLAAN
// ============================================================

bool PresetManager::savePreset(const QString& name)
{
    if (name.trimmed().isEmpty())
        return false;

    // Zoek een nieuw, uniek ID.
    uint16_t id = generateFreeID();

    if (id == 0)
        return false;

    // Maak een momentopname van de huidige configuratie.
    Preset preset(configuration, idManager);

    QString filePath = generateFilePath(id);

    // Bewaar de momentopname als JSON.
    if (!preset.saveToFile(
            filePath,
            id,
            name.trimmed().toStdString()))
    {
        return false;
    }

    // Registreer de preset in de beheerder.
    PresetInfo info;

    info.id = id;
    info.name = name.trimmed();
    info.filePath = filePath;

    presets[id] = info;

    return true;
}

// ============================================================
// PRESET VERWIJDEREN
// ============================================================

bool PresetManager::deletePreset(uint16_t id)
{
    auto iterator = presets.find(id);

    if (iterator == presets.end())
        return false;

    // Verwijder het JSON-bestand.
    if (!QFile::remove(iterator->second.filePath))
        return false;

    // Verwijder de preset uit de beheerder.
    presets.erase(iterator);

    return true;
}

// ============================================================
// PRESET HERNOEMEN
// ============================================================

bool PresetManager::renamePreset(
    uint16_t id,
    const QString& newName
    )
{
    auto iterator = presets.find(id);

    if (iterator == presets.end())
        return false;

    if (newName.trimmed().isEmpty())
        return false;

    // Laad de bestaande preset.
    Preset preset = Preset::loadFromFile(
        iterator->second.filePath,
        idManager
        );

    // Bewaar dezelfde configuratie met een nieuwe naam.
    if (!preset.saveToFile(
            iterator->second.filePath,
            id,
            newName.trimmed().toStdString()))
    {
        return false;
    }

    // Werk de informatie in de beheerder bij.
    iterator->second.name = newName.trimmed();

    return true;
}

// ============================================================
// PRESET LADEN
// ============================================================

std::optional<Preset> PresetManager::loadPreset(uint16_t id) const
{
    auto iterator = presets.find(id);

    if (iterator == presets.end())
        return std::nullopt;

    return Preset::loadFromFile(
        iterator->second.filePath,
        idManager
        );
}

// ============================================================
// PRESETINFORMATIE
// ============================================================

std::vector<PresetInfo> PresetManager::getPresets() const
{
    std::vector<PresetInfo> result;

    for (const auto& entry : presets)
    {
        result.push_back(entry.second);
    }

    return result;
}

std::optional<PresetInfo> PresetManager::getPresetInfo(uint16_t id) const
{
    auto iterator = presets.find(id);

    if (iterator == presets.end())
        return std::nullopt;

    return iterator->second;
}

const QStringList& PresetManager::getLoadErrors() const
{
    return loadErrors;
}

bool PresetManager::presetExists(uint16_t id) const
{
    return presets.find(id) != presets.end();
}

// ============================================================
// MAP
// ============================================================

QString PresetManager::getPresetDirectory() const
{
    return presetDirectory;
}
} // namespace Presets
