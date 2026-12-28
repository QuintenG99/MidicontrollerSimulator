#ifndef MONITOROUTPUT_H
#define MONITOROUTPUT_H

#include <QObject>

#include "midioutput.h"

namespace Midi
{
// Passes the messages to the screen with a signal
class MonitorOutput : public QObject, public MidiOutput
{
    Q_OBJECT

public:
    void send(const QString& sourceName, const MidiMessage& message) override;

signals:
    void messageSent(const QString& sourceName, const MidiMessage& message);
};
} // namespace Midi

#endif // MONITOROUTPUT_H
