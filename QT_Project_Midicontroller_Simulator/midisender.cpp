#include "midisender.h"

namespace Midi
{
// Constructor
MidiSender::MidiSender(QObject* parent)
    : QObject(parent)
{
    // Vereiste 50: useful usage of threads
    // Een aparte thread verstuurt de berichten. Het scherm legt een bericht enkel in de wachtrij en kan meteen verder.
    // Als het versturen traag is, bijvoorbeeld naar echte hardware, blijft de interface zo vlot reageren.
    worker = std::thread(&MidiSender::processQueue, this);
}

// Destructor
// Vereiste 24: at least 2 destructors
// De thread gebruikt de wachtrij van dit object. De destructor sluit eerst de wachtrij en wacht dan met join()
// tot de laatste berichten verstuurd zijn. Zo gebruikt de thread nooit een wachtrij die al verwijderd is.
MidiSender::~MidiSender()
{
    // De werkthread verstuurt eerst alle wachtende berichten en stopt dan.
    queue.close();
    worker.join();
}

void MidiSender::addOutput(std::unique_ptr<MidiOutput> output)
{
    std::lock_guard<std::mutex> lock(outputsMutex);
    outputs.push_back(std::move(output));
}

// Zet een bericht in de wachtrij, zodat het scherm nooit moet wachten
void MidiSender::send(const QString& sourceName, const MidiMessage& message)
{
    queue.push(MidiEvent{sourceName, message});
}

// Verstuur de berichten een voor een, in de volgorde waarin ze gemaakt zijn
void MidiSender::processQueue()
{
    MidiEvent event;

    while (queue.waitAndPop(event))
    {
        std::lock_guard<std::mutex> lock(outputsMutex);

        for (const std::unique_ptr<MidiOutput>& output : outputs)
        {
            output->send(event.sourceName, event.message);
        }
    }
}
} // namespace Midi
