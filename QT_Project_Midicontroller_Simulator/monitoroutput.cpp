#include "monitoroutput.h"

void MonitorOutput::send(const QString& sourceName, const MidiMessage& message)
{
    emit messageSent(sourceName, message);
}
