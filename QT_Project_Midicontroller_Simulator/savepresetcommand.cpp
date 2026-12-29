#include "savepresetcommand.h"

namespace Presets
{
// ============================================================
// CONSTRUCTOR
// ============================================================

SavePresetCommand::SavePresetCommand(
    PresetManager& presetManager,
    const QString& presetName
    )
    : presetManager(presetManager),
    presetName(presetName)
{
}

// ============================================================
// UITVOEREN
// ============================================================

bool SavePresetCommand::execute()
{
    return presetManager.savePreset(presetName);
}
} // namespace Presets
