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
    // Maak de LCD
    lcd.emplace(
        idManager.getID(
            ElementType::LCD,
            1
            )
        );

    // Maak de negen algemene knoppen
    rebuildButtons();
}

// ============================================================
// CONFIGURATIE
// ============================================================

void Sim_Controller::loadConfiguration(
    const Config& newConfiguration,
    uint16_t lcdID
    )
{
    // Laad de configuratie
    configuration = newConfiguration;

    // Werk de LCD bij
    lcd.emplace(lcdID);

    // Bouw het simulatiemodel opnieuw op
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
// BANKBEHEER
// ============================================================

void Sim_Controller::rebuildBanks()
{
    // Verwijder de bestaande banken
    banks.clear();
    currentBankNumber = 1;
    savedBanks.clear();

    // Maak de ingestelde banken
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
        // Maak de bank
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
// LCD-BEHEER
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
// KNOPPENBEHEER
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
