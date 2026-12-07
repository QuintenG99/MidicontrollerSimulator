#ifndef SIM_CONTROLLER_H
#define SIM_CONTROLLER_H

#include <optional>
#include <memory>
#include <vector>
#include <cstdint>

#include "config.h"
#include "idmanager.h"
#include "sim_lcd.h"
#include "sim_bank.h"

class Sim_Controller
{
private:
    // Configuration
    Config configuration;

    // LCD
    std::optional<Sim_Lcd> lcd;

    // Bank management
    std::vector<std::unique_ptr<Sim_Bank>> banks;

public:
    // Constructor
    explicit Sim_Controller(const IDManager& idManager);

    // Configuration
    void loadConfiguration(
        const Config& newConfiguration,
        uint16_t lcdID
        );

    const Config& getConfiguration() const;

    // LCD management
    Sim_Lcd* getLcd();
    const Sim_Lcd* getLcd() const;

    // Bank management
    uint8_t getBankCount() const;

    Sim_Bank* getBank(uint8_t bankNumber);
    const Sim_Bank* getBank(uint8_t bankNumber) const;
};

#endif // SIM_CONTROLLER_H