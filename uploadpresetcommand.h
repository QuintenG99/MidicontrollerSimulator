#ifndef UPLOADPRESETCOMMAND_H
#define UPLOADPRESETCOMMAND_H

#include <cstdint>
#include <functional>

#include <QJsonObject>

#include "command.h"
#include "presetmanager.h"

class UploadPresetCommand : public Command
{
private:

    PresetManager& presetManager;

    uint16_t presetID;

    std::function<bool(const QJsonObject&)> uploadHandler;


public:

    // Constructor
    UploadPresetCommand(
        PresetManager& presetManager,
        uint16_t presetID,
        std::function<bool(const QJsonObject&)> uploadHandler
        );


    // Execute command
    bool execute() override;
};

#endif // UPLOADPRESETCOMMAND_H