#ifndef SIM_PRESETRECEIVER_H
#define SIM_PRESETRECEIVER_H

#include <QJsonObject>

#include "idmanager.h"

class Sim_Controller;

class Sim_PresetReceiver
{
private:
    Sim_Controller& controller;
    const IDManager& idManager;

public:
    Sim_PresetReceiver(
        Sim_Controller& controller,
        const IDManager& idManager
        );

    // Throws a PresetException when the preset is not valid
    void receivePreset(const QJsonObject& json);
};

#endif // SIM_PRESETRECEIVER_H