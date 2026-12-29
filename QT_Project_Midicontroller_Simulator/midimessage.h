#ifndef MIDIMESSAGE_H
#define MIDIMESSAGE_H

#include <cstdint>

namespace Midi
{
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
    // Vereiste 37: 2 useful unsigned chars or other better usage of memory efficient type
    // Kanaal (1-16), nummer en waarde (0-127) passen elk in 1 byte, net zoals in een echt MIDI-bericht.
    // Berichten worden bij elke stap van een encoder gemaakt en gekopieerd, dus klein houden is nuttig.
    uint8_t channel;
    uint8_t number;
    uint8_t value;

public:
    // Constructors
    MidiMessage();
    MidiMessage(MidiMessageType type, uint8_t channel, uint8_t number, uint8_t value);

    // Getters
    MidiMessageType getType() const;
    uint8_t getChannel() const;
    uint8_t getNumber() const;
    uint8_t getValue() const;
};
} // namespace Midi

#endif // MIDIMESSAGE_H
