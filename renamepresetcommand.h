#ifndef RENAMEPRESETCOMMAND_H
#define RENAMEPRESETCOMMAND_H

#include <cstdint>
#include <QString>

#include "command.h"
#include "presetmanager.h"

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


    // Execute command
    bool execute() override;
};

#endif // RENAMEPRESETCOMMAND_H