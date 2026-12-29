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
    // MOMENTOPNAME VAN DE CONFIGURATIE
    // ========================================================

    Configuration::Config configuration;

    // ========================================================
    // IDENTIFICATIE VAN DE LCD
    // ========================================================

    uint16_t lcdID;

public:

    // ========================================================
    // CONSTRUCTOR
    // ========================================================

    Preset(const Configuration::Config& config,
           const Configuration::IDManager& idManager);

    // ========================================================
    // TOEGANG TOT DE CONFIGURATIE
    // ========================================================

    // Vereiste 39: at least 4 useful const references for functions
    // Config bevat alle banken, encoders en knoppen. Bij een upload wordt ze hiermee gelezen zonder extra kopie,
    // en de bewaarde preset kan niet van buitenaf gewijzigd worden.
    const Configuration::Config& getConfiguration() const;

    // ========================================================
    // TOEGANG TOT DE LCD
    // ========================================================

    uint16_t getLcdID() const;

    // ========================================================
    // OMZETTEN NAAR JSON
    // ========================================================

    QJsonObject toJson(uint16_t presetID,
                       const std::string& presetName) const;

    // ========================================================
    // LEZEN UIT JSON
    // ========================================================

    // Gooit een PresetException als de JSON geen geldige preset is
    static Preset fromJson(
        const QJsonObject& json,
        const Configuration::IDManager& idManager,
        uint16_t* presetID = nullptr,
        std::string* presetName = nullptr
        );

    // ========================================================
    // BESTANDSBEHEER
    // ========================================================

    bool saveToFile(const QString& filePath,
                    uint16_t presetID,
                    const std::string& presetName) const;

    // Gooit een PresetException als het bestand niet gelezen kan worden
    static Preset loadFromFile(
        const QString& filePath,
        const Configuration::IDManager& idManager,
        uint16_t* presetID = nullptr,
        std::string* presetName = nullptr
        );
};
} // namespace Presets

#endif // PRESET_H