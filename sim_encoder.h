#ifndef SIM_ENCODER_H
#define SIM_ENCODER_H

#include <cstdint>

class Sim_Encoder
{
private:
    uint16_t id;

public:
    // Constructor
    explicit Sim_Encoder(uint16_t id);

    // Getter
    uint16_t getID() const;
};

#endif // SIM_ENCODER_H