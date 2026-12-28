#include "miditext.h"

namespace Midi
{
namespace
{
QString typeToString(MidiMessageType type)
{
    switch (type)
    {
    case MidiMessageType::ControlChange:
        return "CC";

    case MidiMessageType::NoteOn:
        return "Note On";

    case MidiMessageType::NoteOff:
        return "Note Off";
    }

    return "Unknown";
}
}

QString midiToText(const QString& sourceName, const MidiMessage& message)
{
    return sourceName + QString(" | %1 | kanaal %2 | nr %3 | waarde %4")
                            .arg(typeToString(message.getType()))
                            .arg(message.getChannel())
                            .arg(message.getNumber())
                            .arg(message.getValue());
}
} // namespace Midi
