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
// EXECUTE
// ============================================================

bool UploadPresetCommand::execute()
{
    // Check whether an upload handler exists.
    if (!uploadHandler)
        return false;


    // Retrieve preset information.
    auto presetInfo = presetManager.getPresetInfo(presetID);

    if (!presetInfo.has_value())
        return false;


    // Load preset configuration.
    auto preset = presetManager.loadPreset(presetID);

    if (!preset.has_value())
        return false;


    // Convert preset to JSON.
    QJsonObject json = preset->toJson(
        presetInfo->id,
        presetInfo->name.toStdString()
        );


    // Send JSON to the receiver.
    uploadHandler(json);

    return true;
}
} // namespace Presets
