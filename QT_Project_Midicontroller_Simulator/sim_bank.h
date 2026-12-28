#ifndef SIM_BANK_H
#define SIM_BANK_H

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <cstdint>

#include "sim_encoder.h"
#include "configuration.h"

namespace Simulation
{
// Vereiste 6: useful and correct object composition (explain why)
// Sim_Bank bevat en beheert maximaal acht Sim_Encoder-objecten.
// Elke encoder hoort bij een specifieke bank. Door ze in Sim_Bank te beheren, blijven de encoders en hun werking gekoppeld aan de juiste bank.
class Sim_Bank
{
private:
    // Bank identification
    uint16_t id;
    uint8_t bankNumber;
    std::string name;
    std::optional<Configuration::Color> ledColor;

    // Encoder management
    // Vereiste 40: 2 useful and correct smart pointers
    // Alleen actieve encoders worden aangemaakt, de andere plaatsen blijven nullptr.
    // De bank is de enige eigenaar: verdwijnt de bank bij een nieuwe upload, dan worden haar encoders vanzelf verwijderd.
    std::array<std::unique_ptr<Sim_Encoder>, 8> encoders;

public:
    // Constructor
    Sim_Bank(
        uint16_t id,
        uint8_t bankNumber,
        const Configuration::BankConfig& configuration
        );

    // Copy constructor, also copies the encoders
    Sim_Bank(const Sim_Bank& other);

    // Getters
    uint16_t getID() const;
    uint8_t getBankNumber() const;
    const std::string& getName() const;

    // The color of the encoder, or else of the bank, or else white
    Configuration::Color getEncoderColor(uint8_t position) const;

    Sim_Encoder* getEncoder(uint8_t position);
    const Sim_Encoder* getEncoder(uint8_t position) const;

    // Encoder management
    bool hasEncoder(uint8_t position) const;

    // Set the encoder to its lowest value, returns true when the value has changed
    bool resetEncoder(uint8_t position);
};
} // namespace Simulation

#endif // SIM_BANK_H