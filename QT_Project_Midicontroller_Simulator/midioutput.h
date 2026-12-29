#ifndef MIDIOUTPUT_H
#define MIDIOUTPUT_H

#include <QString>

#include "midimessage.h"

namespace Midi
{
// Vereiste 27: useful proven (dynamic) polymorphism
// MidiSender bewaart een lijst van MidiOutput-pointers en stuurt elk bericht naar allemaal, zonder te weten welke het zijn.
// Tijdens het draaien beslist het echte object wat send() doet: MonitorOutput toont het bericht, LogOutput bewaart het.
// Een nieuwe uitgang, zoals echte hardware, vraagt dus geen enkele wijziging in MidiSender.
class MidiOutput
{
public:
    virtual ~MidiOutput() = default;

    // Wordt opgeroepen vanuit de werkthread van MidiSender
    virtual void send(const QString& sourceName, const MidiMessage& message) = 0;
};
} // namespace Midi

#endif // MIDIOUTPUT_H
