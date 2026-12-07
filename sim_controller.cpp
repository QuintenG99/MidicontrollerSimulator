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
    // Load configuration
    configuration = newConfiguration;

    // Create LCD using the ID from the preset
    lcd.emplace(lcdID);

    // Remove existing banks
    banks.clear();

    // Create configured banks
    for (uint8_t bankNumber = 1;
         bankNumber <= configuration.getBankCount();
         ++bankNumber)
    {
        const BankConfig* bankConfig =
            configuration.getBank(bankNumber);

        if (bankConfig == nullptr)
        {
            continue;
        }

        // Create bank
        banks.push_back(
            std::make_unique<Sim_Bank>(
                bankConfig->id,
                bankNumber,
                *bankConfig
                )
            );
    }
}

const Config& Sim_Controller::getConfiguration() const
{
    return configuration;
}

// LCD management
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

// Bank management
uint8_t Sim_Controller::getBankCount() const
{
    return static_cast<uint8_t>(banks.size());
}

Sim_Bank* Sim_Controller::getBank(uint8_t bankNumber)
{
    if (bankNumber < 1 || bankNumber > banks.size())
    {
        return nullptr;
    }

    return banks[bankNumber - 1].get();
}

const Sim_Bank* Sim_Controller::getBank(uint8_t bankNumber) const
{
    if (bankNumber < 1 || bankNumber > banks.size())
    {
        return nullptr;
    }

    return banks[bankNumber - 1].get();
}