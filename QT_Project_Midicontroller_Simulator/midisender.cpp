#include "midisender.h"

// Constructor
MidiSender::MidiSender(QObject* parent)
    : QObject(parent)
{
    worker = std::thread(&MidiSender::processQueue, this);
}

// Destructor
MidiSender::~MidiSender()
{
    // The worker first sends all waiting messages, then it stops.
    queue.close();
    worker.join();
}

// Add a message to the queue, so the screen never has to wait
void MidiSender::send(const QString& sourceName, const MidiMessage& message)
{
    queue.push(MidiEvent{sourceName, message});
}

// Send the messages one by one, in the order they were created
void MidiSender::processQueue()
{
    MidiEvent event;

    while (queue.waitAndPop(event))
    {
        emit messageSent(event.sourceName, event.message);
    }
}
