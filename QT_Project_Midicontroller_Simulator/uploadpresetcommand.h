#ifndef UPLOADPRESETCOMMAND_H
#define UPLOADPRESETCOMMAND_H

#include <cstdint>
#include <functional>

#include <QJsonObject>

#include "Command.h"
#include "presetmanager.h"

namespace Presets
{
// Vereiste 4: useful and correct inheritance (explain why)
// UploadPresetCommand erft de gemeenschappelijke interface van Command.
class UploadPresetCommand : public Command
{
private:

    PresetManager& presetManager;

    uint16_t presetID;

    std::function<void(const QJsonObject&)> uploadHandler;

public:

    // Constructor
    UploadPresetCommand(
        PresetManager& presetManager,
        uint16_t presetID,
        std::function<void(const QJsonObject&)> uploadHandler
        );

    // Commando uitvoeren
    bool execute() override;
};
} // namespace Presets

#endif // UPLOADPRESETCOMMAND_H