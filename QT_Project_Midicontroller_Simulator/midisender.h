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
// A MIDI message together with the name of the encoder or button that created it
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

    // Every message goes to all outputs
    std::vector<std::unique_ptr<MidiOutput>> outputs;
    std::mutex outputsMutex;

    // Runs in the worker thread
    void processQueue();

public:
    explicit MidiSender(QObject* parent = nullptr);
    ~MidiSender() override;

    // The sender becomes the owner of the output
    void addOutput(std::unique_ptr<MidiOutput> output);

public slots:
    void send(const QString& sourceName, const MidiMessage& message);
};
} // namespace Midi

#endif // MIDISENDER_H
