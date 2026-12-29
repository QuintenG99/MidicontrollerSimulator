#ifndef DELETEPRESETCOMMAND_H
#define DELETEPRESETCOMMAND_H

#include <cstdint>

#include "Command.h"
#include "presetmanager.h"

namespace Presets
{
// Vereiste 4: useful and correct inheritance (explain why)
// DeletePresetCommand erft de gemeenschappelijke interface van Command.
class DeletePresetCommand : public Command
{
private:

    PresetManager& presetManager;

    uint16_t presetID;

public:

    // Constructor
    DeletePresetCommand(
        PresetManager& presetManager,
        uint16_t presetID
        );

    // Commando uitvoeren
    bool execute() override;
};
} // namespace Presets

#endif // DELETEPRESETCOMMAND_H