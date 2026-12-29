#include "renamepresetcommand.h"

namespace Presets
{
// ============================================================
// CONSTRUCTOR
// ============================================================

RenamePresetCommand::RenamePresetCommand(
    PresetManager& presetManager,
    uint16_t presetID,
    const QString& newName
    )
    : presetManager(presetManager),
    presetID(presetID),
    newName(newName)
{
}

// ============================================================
// UITVOEREN
// ============================================================

bool RenamePresetCommand::execute()
{
    return presetManager.renamePreset(presetID, newName);
}
} // namespace Presets
