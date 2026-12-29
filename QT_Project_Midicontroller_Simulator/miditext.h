#ifndef MIDITEXT_H
#define MIDITEXT_H

#include <QString>

#include "midimessage.h"

namespace Midi
{
// Eén leesbare regel, gebruikt door de monitor en het logbestand
QString midiToText(const QString& sourceName, const MidiMessage& message);
} // namespace Midi

#endif // MIDITEXT_H
