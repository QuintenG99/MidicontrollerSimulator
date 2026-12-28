#ifndef SIM_ENCODER_H
#define SIM_ENCODER_H

#include <cstdint>
#include <optional>
#include <string>

#include "configuration.h"
#include "midimessage.h"

class Sim_Encoder
{
private:
    uint16_t id;
    std::string name;

    //MIDI settings, empty when not configured
    std::optional<uint8_t> channel;
    std::optional<uint8_t> ccNumber;

    // MIDI CC range and current value (0 to 127)
    uint8_t minValue;
    uint8_t maxValue;
    uint8_t value;

public:
    // Constructor
    explicit Sim_Encoder(const EncoderConfig& configuration);

    // Getters
    uint16_t getID() const;
    const std::string& getName() const;

    uint8_t getValue() const;

    // Encoder control
    bool rotate(int steps);
    std::optional<MidiMessage> createMessage() const;
};

#endif // SIM_ENCODER_H
