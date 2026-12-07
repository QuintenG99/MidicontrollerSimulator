#ifndef SAVEPRESETCOMMAND_H
#define SAVEPRESETCOMMAND_H

#include <QString>

#include "command.h"
#include "presetmanager.h"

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


    // Execute command
    bool execute() override;
};

#endif // SAVEPRESETCOMMAND_H