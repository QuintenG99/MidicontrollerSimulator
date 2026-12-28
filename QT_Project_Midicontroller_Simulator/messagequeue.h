#ifndef MESSAGEQUEUE_H
#define MESSAGEQUEUE_H

#include <condition_variable>
#include <mutex>
#include <queue>

template <typename T>
class MessageQueue
{
private:
    std::queue<T> messages;
    std::mutex mutex;
    std::condition_variable messageAvailable;
    bool closed = false;

public:
    // Add a message at the back of the queue
    void push(const T& message)
    {
        {
            std::lock_guard<std::mutex> lock(mutex);
            messages.push(message);
        }

        messageAvailable.notify_one();
    }

    // Wait for a message and store it in the given variable.
    // Returns false when the queue is closed and empty.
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

    // Stop waiting. Messages that are still in the queue can be read.
    void close()
    {
        {
            std::lock_guard<std::mutex> lock(mutex);
            closed = true;
        }

        messageAvailable.notify_all();
    }
};

#endif // MESSAGEQUEUE_H
