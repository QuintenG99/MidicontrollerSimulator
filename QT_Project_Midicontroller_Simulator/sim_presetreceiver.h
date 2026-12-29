#ifndef SIM_PRESETRECEIVER_H
#define SIM_PRESETRECEIVER_H

#include <QJsonObject>

#include "idmanager.h"

namespace Simulation
{
class Sim_Controller;

class Sim_PresetReceiver
{
private:
    Sim_Controller& controller;
    const Configuration::IDManager& idManager;

public:
    Sim_PresetReceiver(
        Sim_Controller& controller,
        const Configuration::IDManager& idManager
        );

    // Gooit een PresetException als de preset niet geldig is
    void receivePreset(const QJsonObject& json);
};
} // namespace Simulation

#endif // SIM_PRESETRECEIVER_H