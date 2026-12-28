#ifndef MIDIMESSAGE_H
#define MIDIMESSAGE_H

#include <cstdint>

enum class MidiMessageType : uint8_t
{
    ControlChange,
    NoteOn,
    NoteOff
};


class MidiMessage
{
private:
    MidiMessageType type;
    uint8_t channel;
    uint8_t number;
    uint8_t value;

public:
    //constructors
    MidiMessage();
    MidiMessage(MidiMessageType type, uint8_t channel, uint8_t number, uint8_t value);

    //Getters
    MidiMessageType getType() const;
    uint8_t getChannel() const;
    uint8_t getNumber() const;
    uint8_t getValue() const;
};

#endif // MIDIMESSAGE_H
