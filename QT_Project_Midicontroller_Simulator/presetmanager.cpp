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
// INITIALIZATION
// ============================================================

bool PresetManager::initialize()
{
    presets.clear();
    loadErrors.clear();

    // Create directory if it does not exist.
    QDir directory;

    if (!directory.exists(presetDirectory))
    {
        if (!directory.mkpath(presetDirectory))
            return false;
    }

    QDir presetFolder(presetDirectory);

    // Search for JSON files.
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

        // Only accept filenames containing a numeric ID.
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

        // Validate and load the preset.
        // One damaged file may not stop the other presets from loading.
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

        // The filename ID must match the JSON metadata ID.
        if (loadedID != presetID)
            continue;

        // Prevent duplicate IDs.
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
// FILE PATH GENERATION
// ============================================================

QString PresetManager::generateFilePath(uint16_t id) const
{
    QString fileName = QString("%1.json")
    .arg(id, 4, 10, QChar('0'));

    return QDir(presetDirectory).filePath(fileName);
}


// ============================================================
// FREE ID GENERATION
// ============================================================

uint16_t PresetManager::generateFreeID() const
{
    for (uint32_t id = 1; id <= 65535; id++)
    {
        uint16_t candidate = static_cast<uint16_t>(id);

        // A damaged preset is not in the list, but its file may not be overwritten.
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
// SAVE PRESET
// ============================================================

bool PresetManager::savePreset(const QString& name)
{
    if (name.trimmed().isEmpty())
        return false;

    // Generate a new unique ID.
    uint16_t id = generateFreeID();

    if (id == 0)
        return false;

    // Create a snapshot of the current configuration.
    Preset preset(configuration, idManager);

    QString filePath = generateFilePath(id);

    // Save snapshot to JSON.
    if (!preset.saveToFile(
            filePath,
            id,
            name.trimmed().toStdString()))
    {
        return false;
    }

    // Register preset in manager.
    PresetInfo info;

    info.id = id;
    info.name = name.trimmed();
    info.filePath = filePath;

    presets[id] = info;

    return true;
}


// ============================================================
// DELETE PRESET
// ============================================================

bool PresetManager::deletePreset(uint16_t id)
{
    auto iterator = presets.find(id);

    if (iterator == presets.end())
        return false;

    // Remove JSON file.
    if (!QFile::remove(iterator->second.filePath))
        return false;

    // Remove entry from manager.
    presets.erase(iterator);

    return true;
}


// ============================================================
// RENAME PRESET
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

    // Load existing preset.
    Preset preset = Preset::loadFromFile(
        iterator->second.filePath,
        idManager
        );

    // Save the same configuration with a new name.
    if (!preset.saveToFile(
            iterator->second.filePath,
            id,
            newName.trimmed().toStdString()))
    {
        return false;
    }

    // Update manager information.
    iterator->second.name = newName.trimmed();

    return true;
}


// ============================================================
// LOAD PRESET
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
// PRESET INFORMATION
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
// DIRECTORY
// ============================================================

QString PresetManager::getPresetDirectory() const
{
    return presetDirectory;
}
} // namespace Presets
