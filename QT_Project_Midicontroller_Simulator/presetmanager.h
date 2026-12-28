#ifndef PRESETMANAGER_H
#define PRESETMANAGER_H

#include <cstdint>
#include <map>
#include <optional>
#include <vector>

#include <QString>

#include "preset.h"
#include "config.h"
#include "idmanager.h"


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

    Config& configuration;

    IDManager idManager;

    QString presetDirectory;

    std::map<uint16_t, PresetInfo> presets;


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
        Config& configuration,
        const IDManager& idManager,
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

    std::optional<Preset> loadPreset(uint16_t id) const;


    // ========================================================
    // PRESET INFORMATION
    // ========================================================

    std::vector<PresetInfo> getPresets() const;

    std::optional<PresetInfo> getPresetInfo(uint16_t id) const;

    bool presetExists(uint16_t id) const;

    uint16_t getNextFreeID() const;


    // ========================================================
    // DIRECTORY
    // ========================================================

    QString getPresetDirectory() const;

};

#endif // PRESETMANAGER_H