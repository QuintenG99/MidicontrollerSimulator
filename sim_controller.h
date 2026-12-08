#ifndef SIM_CONTROLLER_H
#define SIM_CONTROLLER_H

#include <optional>
#include <memory>
#include <vector>
#include <array>
#include <cstdint>

#include "config.h"
#include "idmanager.h"
#include "sim_lcd.h"
#include "sim_bank.h"
#include "sim_button.h"

// Vereiste 2: Correcte abstractie - Sim_Controller beheert de gesimuleerde hardwareonderdelen.
// Vereiste 6: Objectcompositie - Sim_Controller bevat en beheert: Config, Sim_Lcd, Sim_Bank en Sim_Button objecten.
class Sim_Controller
{
private:
    // Configuration
    Config configuration;

    // LCD
    std::optional<Sim_Lcd> lcd;

    // Bank management
    std::vector<std::unique_ptr<Sim_Bank>> banks;

    // Button management
    std::array<std::unique_ptr<Sim_Button>, 9> buttons;

public:
    // Constructor
    explicit Sim_Controller(const IDManager& idManager);

    // Configuration
    void loadConfiguration(
        const Config& newConfiguration,
        uint16_t lcdID
        );

    Config& getConfiguration();
    const Config& getConfiguration() const;

    // Bank management
    void rebuildBanks();

    uint8_t getBankCount() const;

    Sim_Bank* getBank(uint8_t bankNumber);
    const Sim_Bank* getBank(uint8_t bankNumber) const;

    // LCD management
    Sim_Lcd* getLcd();
    const Sim_Lcd* getLcd() const;

    // Button management
    Sim_Button* getButton(uint8_t buttonNumber);
    const Sim_Button* getButton(uint8_t buttonNumber) const;
};

#endif // SIM_CONTROLLER_H