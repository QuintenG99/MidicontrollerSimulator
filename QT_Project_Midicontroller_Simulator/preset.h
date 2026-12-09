#ifndef PRESET_H
#define PRESET_H

#include <optional>
#include <string>
#include <cstdint>

#include <QString>
#include <QJsonObject>

#include "config.h"
#include "idmanager.h"

class Preset
{
private:

    // ========================================================
    // CONFIGURATION SNAPSHOT
    // ========================================================

    Config configuration;

    // ========================================================
    // LCD IDENTIFICATION
    // ========================================================

    uint16_t lcdID;


public:

    // ========================================================
    // CONSTRUCTOR
    // ========================================================

    Preset(const Config& config,
           const IDManager& idManager);


    // ========================================================
    // CONFIGURATION ACCESS
    // ========================================================

    const Config& getConfiguration() const;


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

    static std::optional<Preset> fromJson(
        const QJsonObject& json,
        const IDManager& idManager,
        uint16_t* presetID = nullptr,
        std::string* presetName = nullptr
        );


    // ========================================================
    // FILE MANAGEMENT
    // ========================================================

    bool saveToFile(const QString& filePath,
                    uint16_t presetID,
                    const std::string& presetName) const;

    static std::optional<Preset> loadFromFile(
        const QString& filePath,
        const IDManager& idManager,
        uint16_t* presetID = nullptr,
        std::string* presetName = nullptr
        );
};

#endif // PRESET_H