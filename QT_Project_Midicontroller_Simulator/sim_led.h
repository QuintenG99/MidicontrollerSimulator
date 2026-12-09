#ifndef SIM_LED_H
#define SIM_LED_H

#include <cstdint>
#include "color.h"

class Sim_Led
{
private:
    uint16_t id;
    bool active;
    Color color;

public:
    // Constructors
    Sim_Led();
    explicit Sim_Led(uint16_t id);

    // Getters
    uint16_t getID() const;
    bool isActive() const;
    Color getColor() const;

    // Setters
    void setActive(bool active);
    void setColor(const Color& color);

    // LED control
    void turnOn();
    void turnOff();
};

#endif // SIM_LED_H