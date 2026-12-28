#ifndef MIDISENDER_H
#define MIDISENDER_H

#include <QObject>
#include <QString>

#include <thread>

#include "messagequeue.h"
#include "midimessage.h"

// A MIDI message together with the name of the encoder that created it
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

    // Runs in the worker thread
    void processQueue();

public:
    explicit MidiSender(QObject* parent = nullptr);
    ~MidiSender() override;

public slots:
    void send(const QString& sourceName, const MidiMessage& message);

signals:
    void messageSent(const QString& sourceName, const MidiMessage& message);
};

#endif // MIDISENDER_H
