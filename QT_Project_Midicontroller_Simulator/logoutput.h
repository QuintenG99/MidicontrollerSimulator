#ifndef LOGOUTPUT_H
#define LOGOUTPUT_H

#include <QStringList>

#include <mutex>

#include "midioutput.h"

namespace Midi
{
// Onthoudt de berichten, zodat de gebruiker ze in een bestand kan bewaren
class LogOutput : public MidiOutput
{
private:
    static constexpr int MAX_LINES = 10000;

    QStringList lines;

    // send() draait in de werkthread, saveToFile() in de thread van het scherm
    mutable std::mutex mutex;

public:
    void send(const QString& sourceName, const MidiMessage& message) override;

    bool saveToFile(const QString& filePath) const;
};
} // namespace Midi

#endif // LOGOUTPUT_H
