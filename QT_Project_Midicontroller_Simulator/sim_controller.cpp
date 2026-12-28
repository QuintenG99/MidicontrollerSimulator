#include "sim_controller.h"

namespace Simulation
{
using namespace Configuration;

// ============================================================
// CONSTRUCTOR
// ============================================================

Sim_Controller::Sim_Controller(const IDManager& idManager)
    : configuration(idManager)
{
    // Create LCD
    lcd.emplace(
        idManager.getID(
            ElementType::LCD,
            1
            )
        );

    // Create nine general buttons
    rebuildButtons();
}


// ============================================================
// CONFIGURATION
// ============================================================

void Sim_Controller::loadConfiguration(
    const Config& newConfiguration,
    uint16_t lcdID
    )
{
    // Load configuration
    configuration = newConfiguration;

    // Update LCD
    lcd.emplace(lcdID);

    // Rebuild simulation model
    rebuildBanks();
    rebuildButtons();
}


Config& Sim_Controller::getConfiguration()
{
    return configuration;
}


const Config& Sim_Controller::getConfiguration() const
{
    return configuration;
}


// ============================================================
// BANK MANAGEMENT
// ============================================================

void Sim_Controller::rebuildBanks()
{
    // Remove existing banks
    banks.clear();
    currentBankNumber = 1;
    savedBanks.clear();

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

        // Vereiste 45: useful container class
        // Het aantal banken (0 tot 8) staat pas vast als er een preset geüpload wordt.
        // Een std::vector groeit mee met push_back() en kent via size() altijd het juiste aantal, wat changeBank() gebruikt om een bank te controleren.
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


uint8_t Sim_Controller::getBankCount() const
{
    return static_cast<uint8_t>(banks.size());
}


uint8_t Sim_Controller::getCurrentBankNumber() const
{
    return currentBankNumber;
}


bool Sim_Controller::changeBank(uint8_t bankNumber)
{
    if (getBank(bankNumber) == nullptr)
    {
        return false;
    }

    currentBankNumber = bankNumber;

    return true;
}


void Sim_Controller::saveBanks()
{
    savedBanks.clear();

    for (const std::unique_ptr<Sim_Bank>& bank : banks)
    {
        savedBanks.push_back(std::make_unique<Sim_Bank>(*bank));
    }
}


void Sim_Controller::forgetSavedBanks()
{
    savedBanks.clear();
}


bool Sim_Controller::restoreBanks()
{
    if (savedBanks.empty())
    {
        return false;
    }

    banks = std::move(savedBanks);
    savedBanks.clear();

    return true;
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


// ============================================================
// LCD MANAGEMENT
// ============================================================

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


// ============================================================
// BUTTON MANAGEMENT
// ============================================================

void Sim_Controller::rebuildButtons()
{
    for (uint8_t i = 0; i < buttons.size(); ++i)
    {
        const ButtonConfig* buttonConfig =
            configuration.getButton(65 + i);

        if (buttonConfig == nullptr)
        {
            continue;
        }

        buttons[i] = std::make_unique<Sim_Button>(*buttonConfig);
    }
}



Sim_Button* Sim_Controller::getButton(uint8_t buttonNumber)
{
    if (buttonNumber < 1 || buttonNumber > buttons.size())
    {
        return nullptr;
    }

    return buttons[buttonNumber - 1].get();
}


const Sim_Button* Sim_Controller::getButton(uint8_t buttonNumber) const
{
    if (buttonNumber < 1 || buttonNumber > buttons.size())
    {
        return nullptr;
    }

    return buttons[buttonNumber - 1].get();
}
} // namespace Simulation
