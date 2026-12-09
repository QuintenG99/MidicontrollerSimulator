#include "sim_presetreceiver.h"

#include "sim_controller.h"
#include "preset.h"

// Constructor
Sim_PresetReceiver::Sim_PresetReceiver(
    Sim_Controller& controller,
    const IDManager& idManager
    )
    : controller(controller),
    idManager(idManager)
{
}

// Receive preset
bool Sim_PresetReceiver::receivePreset(const QJsonObject& json)
{
    std::optional<Preset> preset =
        Preset::fromJson(json, idManager);

    if (!preset.has_value())
    {
        return false;
    }

    controller.loadConfiguration(
        preset->getConfiguration(),
        preset->getLcdID()
        );

    return true;
}