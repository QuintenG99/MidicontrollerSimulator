#ifndef SIM_ENCODER_H
#define SIM_ENCODER_H

#include <cstdint>

class Sim_Encoder
{
private:
    uint16_t id;

    // MIDI CC range and current value (0 to 127)
    uint8_t minValue;
    uint8_t maxValue;
    uint8_t value;

public:
    // Constructor
    Sim_Encoder(uint16_t id, uint8_t minValue, uint8_t maxValue);

    // Getters
    uint16_t getID() const;
    uint8_t getValue() const;

    // Encoder control
    bool rotate(int steps);
};

#endif // SIM_ENCODER_H
