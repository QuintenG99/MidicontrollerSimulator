#include "sim_controller.h"

// Constructor
Sim_Controller::Sim_Controller(const IDManager& idManager)
    : configuration(idManager)
{
}

// Configuration
void Sim_Controller::loadConfiguration(
    const Config& newConfiguration,
    uint16_t lcdID
    )
{
    configuration = newConfiguration;

    // Create LCD using the ID received from the preset JSON
    lcd.emplace(lcdID);
}

const Config& Sim_Controller::getConfiguration() const
{
    return configuration;
}

// LCD
Sim_Lcd* Sim_Controller::getLcd()
{
    if (!lcd.has_value())
    {
        return nullptr;
    }

    return &lcd.value();
}

const Sim_Lcd* Sim_Controller::getLcd() const
{
    if (!lcd.has_value())
    {
        return nullptr;
    }

    return &lcd.value();
}