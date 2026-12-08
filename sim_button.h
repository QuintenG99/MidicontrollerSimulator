#ifndef SIM_BUTTON_H
#define SIM_BUTTON_H

#include <cstdint>
#include "sim_buttonstate.h"

// Vereiste 3: Encapsulatie - De interne toestand van de knop
// wordt beschermd en uitsluitend via publieke functies aangepast.
class Sim_Button
{
private:
    uint16_t id;
    Sim_ButtonState state;

public:
    // Constructor
    explicit Sim_Button(uint16_t id);

    // Getters
    uint16_t getID() const;
    Sim_ButtonState getState() const;
    bool isPressed() const;

    // State management
    bool setState(Sim_ButtonState state);

    void press();
    void release();
};

#endif // SIM_BUTTON_H