#include "sim_presetreceiver.h"

#include "sim_controller.h"
#include "preset.h"

namespace Simulation
{
using namespace Configuration;
using namespace Presets;

// Constructor
Sim_PresetReceiver::Sim_PresetReceiver(
    Sim_Controller& controller,
    const IDManager& idManager
    )
    : controller(controller),
    idManager(idManager)
{
}

// Preset ontvangen
void Sim_PresetReceiver::receivePreset(const QJsonObject& json)
{
    const Preset preset = Preset::fromJson(json, idManager);

    controller.loadConfiguration(
        preset.getConfiguration(),
        preset.getLcdID()
        );
}
} // namespace Simulation
