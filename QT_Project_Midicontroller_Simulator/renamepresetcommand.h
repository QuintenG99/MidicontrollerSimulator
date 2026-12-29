#ifndef RENAMEPRESETCOMMAND_H
#define RENAMEPRESETCOMMAND_H

#include <cstdint>
#include <QString>

#include "Command.h"
#include "presetmanager.h"

namespace Presets
{
// Vereiste 4: useful and correct inheritance (explain why)
// RenamePresetCommand erft de gemeenschappelijke interface van Command.
class RenamePresetCommand : public Command
{
private:

    PresetManager& presetManager;

    uint16_t presetID;

    QString newName;

public:

    // Constructor
    RenamePresetCommand(
        PresetManager& presetManager,
        uint16_t presetID,
        const QString& newName
        );

    // Commando uitvoeren
    bool execute() override;
};
} // namespace Presets

#endif // RENAMEPRESETCOMMAND_H