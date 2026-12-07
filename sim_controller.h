#ifndef SIM_CONTROLLER_H
#define SIM_CONTROLLER_H

#include <optional>

#include "config.h"
#include "idmanager.h"
#include "sim_lcd.h"

class Sim_Controller
{
private:
    Config configuration;

    std::optional<Sim_Lcd> lcd;

public:
    explicit Sim_Controller(const IDManager& idManager);

    void loadConfiguration(
        const Config& newConfiguration,
        uint16_t lcdID
        );

    const Config& getConfiguration() const;

    Sim_Lcd* getLcd();
    const Sim_Lcd* getLcd() const;
};

#endif // SIM_CONTROLLER_H