#ifndef SAVEPRESETCOMMAND_H
#define SAVEPRESETCOMMAND_H

#include <QString>

#include "Command.h"
#include "presetmanager.h"

namespace Presets
{
// Vereiste 4: useful and correct inheritance (explain why)
// SavePresetCommand erft de gemeenschappelijke interface van Command.
class SavePresetCommand : public Command
{
private:

    PresetManager& presetManager;

    QString presetName;

public:

    // Constructor
    SavePresetCommand(
        PresetManager& presetManager,
        const QString& presetName
        );

    // Commando uitvoeren
    bool execute() override;
};
} // namespace Presets

#endif // SAVEPRESETCOMMAND_H