#ifndef LOGOUTPUT_H
#define LOGOUTPUT_H

#include <QStringList>

#include <mutex>

#include "midioutput.h"

namespace Midi
{
// Remembers the messages, so the user can save them in a file
class LogOutput : public MidiOutput
{
private:
    static constexpr int MAX_LINES = 10000;

    QStringList lines;

    // send() runs in the worker thread, saveToFile() in the thread of the screen
    mutable std::mutex mutex;

public:
    void send(const QString& sourceName, const MidiMessage& message) override;

    bool saveToFile(const QString& filePath) const;
};
} // namespace Midi

#endif // LOGOUTPUT_H
