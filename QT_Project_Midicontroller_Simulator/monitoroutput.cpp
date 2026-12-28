#include "monitoroutput.h"

namespace Midi
{
void MonitorOutput::send(const QString& sourceName, const MidiMessage& message)
{
    emit messageSent(sourceName, message);
}
} // namespace Midi
