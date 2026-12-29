#ifndef MESSAGEQUEUE_H
#define MESSAGEQUEUE_H

#include <condition_variable>
#include <mutex>
#include <queue>

namespace Midi
{
// Vereiste 34: useful template function or class
// De wachtrij werkt voor elk soort bericht. Nu bewaart ze MidiEvent-objecten (naam + MIDI-bericht) in MidiSender.
// Voor een ander type, bijvoorbeeld berichten naar echte hardware, moet de code met mutex en wachten niet opnieuw geschreven worden.
template <typename T>
class MessageQueue
{
private:
    std::queue<T> messages;
    std::mutex mutex;
    std::condition_variable messageAvailable;
    bool closed = false;

public:
    // Vereiste 39: at least 4 useful const references for functions
    // push() krijgt het bericht via const&. Zo is er maar één kopie nodig, die in de wachtrij zelf,
    // en blijft het bericht van de afzender ongewijzigd.
    // Voegt achteraan in de wachtrij een bericht toe
    void push(const T& message)
    {
        {
            std::lock_guard<std::mutex> lock(mutex);
            messages.push(message);
        }

        messageAvailable.notify_one();
    }

    // Vereiste 43: 2 useful (modern) call-by-references
    // De functie vult de variabele van de aanroeper in via T&. De return-waarde blijft zo vrij om te zeggen of er nog een bericht was.
    // Zonder & zou alleen een kopie ingevuld worden en zou MidiSender altijd een leeg bericht versturen.
    // Wacht op een bericht en bewaart het in de gegeven variabele.
    // Geeft false als de wachtrij gesloten en leeg is.
    bool waitAndPop(T& message)
    {
        std::unique_lock<std::mutex> lock(mutex);

        messageAvailable.wait(lock, [this]() { return closed || !messages.empty(); });

        if (messages.empty())
        {
            return false;
        }

        message = messages.front();
        messages.pop();
        return true;
    }

    // Stopt met wachten. Berichten die nog in de wachtrij zitten, kunnen gelezen worden.
    void close()
    {
        {
            std::lock_guard<std::mutex> lock(mutex);
            closed = true;
        }

        messageAvailable.notify_all();
    }
};
} // namespace Midi

#endif // MESSAGEQUEUE_H
