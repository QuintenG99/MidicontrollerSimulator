#ifndef MIDISENDER_H
#define MIDISENDER_H

#include <QObject>
#include <QString>

#include <memory>
#include <mutex>
#include <thread>
#include <vector>

#include "messagequeue.h"
#include "midimessage.h"
#include "midioutput.h"

namespace Midi
{
// Een MIDI-bericht samen met de naam van de encoder of knop die het gemaakt heeft
struct MidiEvent
{
    QString sourceName;
    MidiMessage message;
};

class MidiSender : public QObject
{
    Q_OBJECT

private:
    MessageQueue<MidiEvent> queue;
    std::thread worker;

    // Elk bericht gaat naar alle uitgangen
    std::vector<std::unique_ptr<MidiOutput>> outputs;
    std::mutex outputsMutex;

    // Draait in de werkthread
    void processQueue();

public:
    explicit MidiSender(QObject* parent = nullptr);
    ~MidiSender() override;

    // De sender wordt de eigenaar van de uitgang
    void addOutput(std::unique_ptr<MidiOutput> output);

public slots:
    void send(const QString& sourceName, const MidiMessage& message);
};
} // namespace Midi

#endif // MIDISENDER_H
