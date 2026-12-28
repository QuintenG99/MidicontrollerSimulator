#ifndef MIDITEXT_H
#define MIDITEXT_H

#include <QString>

#include "midimessage.h"

namespace Midi
{
// One readable line, used by the monitor and the log file
QString midiToText(const QString& sourceName, const MidiMessage& message);
} // namespace Midi

#endif // MIDITEXT_H
