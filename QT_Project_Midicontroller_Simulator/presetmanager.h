#ifndef PRESETMANAGER_H
#define PRESETMANAGER_H

#include <cstdint>
#include <map>
#include <optional>
#include <vector>

#include <QString>
#include <QStringList>

#include "preset.h"
#include "config.h"
#include "idmanager.h"

namespace Presets
{
// ============================================================
// PRESET INFORMATION
// ============================================================

struct PresetInfo
{
    uint16_t id = 0;
    QString name;
    QString filePath;
};


// ============================================================
// PRESET MANAGER
// ============================================================

class PresetManager
{
private:

    // ========================================================
    // ATTRIBUTES
    // ========================================================

    Configuration::Config& configuration;

    Configuration::IDManager idManager;

    QString presetDirectory;

    std::map<uint16_t, PresetInfo> presets;

    // Why some files could not be loaded
    QStringList loadErrors;


    // ========================================================
    // PRIVATE FUNCTIONS
    // ========================================================

    QString generateFilePath(uint16_t id) const;

    uint16_t generateFreeID() const;


public:

    // ========================================================
    // CONSTRUCTOR
    // ========================================================

    // Vereiste 30: default values in function definition
    // MainWindow geeft geen map mee en gebruikt zo automatisch de map "Presets".
    // Wie een andere map nodig heeft, bijvoorbeeld om te testen, kan die als derde argument meegeven.
    PresetManager(
        Configuration::Config& configuration,
        const Configuration::IDManager& idManager,
        const QString& presetDirectory = "Presets"
        );


    // ========================================================
    // INITIALIZATION
    // ========================================================

    bool initialize();


    // ========================================================
    // PRESET MANAGEMENT
    // ========================================================

    bool savePreset(const QString& name);

    bool deletePreset(uint16_t id);

    bool renamePreset(uint16_t id, const QString& newName);


    // ========================================================
    // PRESET LOADING
    // ========================================================

    // Empty when the ID does not exist, throws a PresetException when the file is damaged
    std::optional<Preset> loadPreset(uint16_t id) const;


    // ========================================================
    // PRESET INFORMATION
    // ========================================================

    std::vector<PresetInfo> getPresets() const;

    std::optional<PresetInfo> getPresetInfo(uint16_t id) const;

    const QStringList& getLoadErrors() const;

    bool presetExists(uint16_t id) const;

    uint16_t getNextFreeID() const;


    // ========================================================
    // DIRECTORY
    // ========================================================

    QString getPresetDirectory() const;

};
} // namespace Presets

#endif // PRESETMANAGER_H