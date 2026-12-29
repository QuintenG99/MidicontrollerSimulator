#ifndef SIM_LED_H
#define SIM_LED_H

#include <cstdint>
#include "color.h"

namespace Simulation
{
class Sim_Led
{
private:
    uint16_t id;
    bool active;
    Configuration::Color color;

public:
    // Constructors
    Sim_Led();
    explicit Sim_Led(uint16_t id);

    // Getters
    uint16_t getID() const;
    bool isActive() const;
    Configuration::Color getColor() const;

    // Setters
    void setActive(bool active);
    void setColor(const Configuration::Color& color);

    // Bediening van de leds
    void turnOn();
    void turnOff();
};
} // namespace Simulation

#endif // SIM_LED_H