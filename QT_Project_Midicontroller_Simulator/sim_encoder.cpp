#include "sim_encoder.h"

// Constructor
Sim_Encoder::Sim_Encoder(uint16_t id)
    : id(id)
{
}

// Getter
uint16_t Sim_Encoder::getID() const
{
    return id;
}