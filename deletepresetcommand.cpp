#include "deletepresetcommand.h"


// ============================================================
// CONSTRUCTOR
// ============================================================

DeletePresetCommand::DeletePresetCommand(
    PresetManager& presetManager,
    uint16_t presetID
    )
    : presetManager(presetManager),
    presetID(presetID)
{
}


// ============================================================
// EXECUTE
// ============================================================

bool DeletePresetCommand::execute()
{
    return presetManager.deletePreset(presetID);
}