#include "sim_bank.h"

namespace Simulation
{
using namespace Configuration;

// Constructor
Sim_Bank::Sim_Bank(
    uint16_t id,
    uint8_t bankNumber,
    const BankConfig& configuration
    )
    : id(id),
    bankNumber(bankNumber),
    name(configuration.name),
    ledColor(configuration.ledColor)
{
    // Maak de actieve encoders
    for (uint8_t position = 0; position < encoders.size(); ++position)
    {
        if (configuration.activeEncoders[position])
        {
            encoders[position] =
                std::make_unique<Sim_Encoder>(
                    configuration.encoders[position]
                    );
        }
    }
}

// Vereiste 23: at least 2 copy constructors
// Voor een Bank Reset bewaart Sim_Controller een kopie van elke bank, zodat de reset ongedaan gemaakt kan worden.
// De encoders zitten in unique_ptr's. Daarom krijgt de kopie eigen encoders: een reset van het origineel verandert de bewaarde waarden niet.
Sim_Bank::Sim_Bank(const Sim_Bank& other)
    : id(other.id),
    bankNumber(other.bankNumber),
    name(other.name),
    ledColor(other.ledColor)
{
    for (uint8_t position = 0; position < encoders.size(); ++position)
    {
        if (other.encoders[position] != nullptr)
        {
            encoders[position] =
                std::make_unique<Sim_Encoder>(*other.encoders[position]);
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

const std::string& Sim_Bank::getName() const
{
    return name;
}

Color Sim_Bank::getEncoderColor(uint8_t position) const
{
    const Sim_Encoder* encoder = getEncoder(position);

    if (encoder != nullptr && encoder->getLedColor().has_value())
    {
        return *encoder->getLedColor();
    }

    return ledColor.value_or(Color{255, 255, 255});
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

// Encoderbeheer
bool Sim_Bank::hasEncoder(uint8_t position) const
{
    if (position >= encoders.size())
    {
        return false;
    }

    return encoders[position] != nullptr;
}

// Bediening van de encoder
bool Sim_Bank::resetEncoder(uint8_t position)
{
    Sim_Encoder* encoder = getEncoder(position);

    return encoder != nullptr && encoder->reset();
}
} // namespace Simulation
