#ifndef UPLOADPRESETCOMMAND_H
#define UPLOADPRESETCOMMAND_H

#include <cstdint>
#include <functional>

#include <QJsonObject>

#include "command.h"
#include "presetmanager.h"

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


    // Execute command
    bool execute() override;
};

#endif // UPLOADPRESETCOMMAND_H