#include "uploadpresetcommand.h"

namespace Presets
{
// ============================================================
// CONSTRUCTOR
// ============================================================

UploadPresetCommand::UploadPresetCommand(
    PresetManager& presetManager,
    uint16_t presetID,
    std::function<void(const QJsonObject&)> uploadHandler
    )
    : presetManager(presetManager),
    presetID(presetID),
    uploadHandler(uploadHandler)
{
}

// ============================================================
// UITVOEREN
// ============================================================

bool UploadPresetCommand::execute()
{
    // Controleer of er een uploadfunctie is.
    if (!uploadHandler)
        return false;

    // Vraag de presetinformatie op.
    auto presetInfo = presetManager.getPresetInfo(presetID);

    if (!presetInfo.has_value())
        return false;

    // Laad de configuratie van de preset.
    auto preset = presetManager.loadPreset(presetID);

    if (!preset.has_value())
        return false;

    // Zet de preset om naar JSON.
    QJsonObject json = preset->toJson(
        presetInfo->id,
        presetInfo->name.toStdString()
        );

    // Stuur de JSON naar de ontvanger.
    uploadHandler(json);

    return true;
}
} // namespace Presets
