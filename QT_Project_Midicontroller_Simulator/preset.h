#ifndef PRESET_H
#define PRESET_H

#include <optional>
#include <string>
#include <cstdint>

#include <QString>
#include <QJsonObject>

#include "config.h"
#include "idmanager.h"

namespace Presets
{
class Preset
{
private:

    // ========================================================
    // CONFIGURATION SNAPSHOT
    // ========================================================

    Configuration::Config configuration;

    // ========================================================
    // LCD IDENTIFICATION
    // ========================================================

    uint16_t lcdID;


public:

    // ========================================================
    // CONSTRUCTOR
    // ========================================================

    Preset(const Configuration::Config& config,
           const Configuration::IDManager& idManager);


    // ========================================================
    // CONFIGURATION ACCESS
    // ========================================================

    // Vereiste 39: at least 4 useful const references for functions
    // Config bevat alle banken, encoders en knoppen. Bij een upload wordt ze hiermee gelezen zonder extra kopie,
    // en de bewaarde preset kan niet van buitenaf gewijzigd worden.
    const Configuration::Config& getConfiguration() const;


    // ========================================================
    // LCD ACCESS
    // ========================================================

    uint16_t getLcdID() const;


    // ========================================================
    // JSON SERIALIZATION
    // ========================================================

    QJsonObject toJson(uint16_t presetID,
                       const std::string& presetName) const;


    // ========================================================
    // JSON DESERIALIZATION
    // ========================================================

    // Throws a PresetException when the JSON is not a valid preset
    static Preset fromJson(
        const QJsonObject& json,
        const Configuration::IDManager& idManager,
        uint16_t* presetID = nullptr,
        std::string* presetName = nullptr
        );


    // ========================================================
    // FILE MANAGEMENT
    // ========================================================

    bool saveToFile(const QString& filePath,
                    uint16_t presetID,
                    const std::string& presetName) const;

    // Throws a PresetException when the file cannot be read
    static Preset loadFromFile(
        const QString& filePath,
        const Configuration::IDManager& idManager,
        uint16_t* presetID = nullptr,
        std::string* presetName = nullptr
        );
};
} // namespace Presets

#endif // PRESET_H