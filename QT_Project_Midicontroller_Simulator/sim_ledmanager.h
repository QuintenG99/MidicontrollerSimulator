#ifndef SIM_LEDMANAGER_H
#define SIM_LEDMANAGER_H

#include <array>
#include <cstdint>
#include "sim_led.h"

namespace Simulation
{
class Sim_LedManager
{
private:
    static constexpr uint8_t LED_COUNT = 12;

    uint8_t ledRingNumber;
    std::array<Sim_Led, LED_COUNT> leds;

public:
    // Constructor
    explicit Sim_LedManager(uint8_t ledRingNumber);

    // Getters
    uint8_t getLedRingNumber() const;
    uint8_t getLedCount() const;

    Sim_Led* getLed(uint8_t ledNumber);
    const Sim_Led* getLed(uint8_t ledNumber) const;

    // Bediening van de leds
    void turnOnAll();
    void turnOffAll();
    void setAllColor(const Configuration::Color& color);
};
} // namespace Simulation

#endif // SIM_LEDMANAGER_H