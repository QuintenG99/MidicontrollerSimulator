#include "sim_bank.h"

// Constructor
Sim_Bank::Sim_Bank(
    uint16_t id,
    uint8_t bankNumber,
    const BankConfig& configuration
    )
    : id(id),
    bankNumber(bankNumber)
{
    // Create active encoders
    for (uint8_t position = 0; position < encoders.size(); ++position)
    {
        if (configuration.activeEncoders[position])
        {
            encoders[position] =
                std::make_unique<Sim_Encoder>(
                    configuration.encoders[position].id,
                    configuration.encoders[position].minMidiCCValue,
                    configuration.encoders[position].maxMidiCCValue
                    );
        }
    }
}

// Getters
uint16_t Sim_Bank::getID() const
{
    return id;
}

uint8_t Sim_Bank::getBankNumber() const
{
    return bankNumber;
}

Sim_Encoder* Sim_Bank::getEncoder(uint8_t position)
{
    if (position >= encoders.size())
    {
        return nullptr;
    }

    return encoders[position].get();
}

const Sim_Encoder* Sim_Bank::getEncoder(uint8_t position) const
{
    if (position >= encoders.size())
    {
        return nullptr;
    }

    return encoders[position].get();
}

// Encoder management
bool Sim_Bank::hasEncoder(uint8_t position) const
{
    if (position >= encoders.size())
    {
        return false;
    }

    return encoders[position] != nullptr;
}

// Encoder control
void Sim_Bank::resetEncoder(uint8_t position)
{
    Sim_Encoder* encoder = getEncoder(position);

    if (encoder == nullptr)
    {
        return;
    }

    // Reset functionality will be implemented in Sim_Encoder.
}

void Sim_Bank::resetAllEncoders()
{
    for (uint8_t position = 0; position < encoders.size(); ++position)
    {
        resetEncoder(position);
    }
}