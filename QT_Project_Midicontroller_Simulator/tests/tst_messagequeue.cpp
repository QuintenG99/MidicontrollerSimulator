#include <QtTest>

#include <chrono>
#include <future>
#include <thread>
#include <vector>

#include "messagequeue.h"

namespace Tests
{
using namespace Midi;

class MessageQueueTest : public QObject
{
    Q_OBJECT

private slots:
    void keepsTheOrder()
    {
        MessageQueue<int> queue;

        queue.push(1);
        queue.push(2);

        int message = 0;

        QVERIFY(queue.waitAndPop(message));
        QCOMPARE(message, 1);

        QVERIFY(queue.waitAndPop(message));
        QCOMPARE(message, 2);
    }

    // Wachtende berichten mogen niet verloren gaan als het programma sluit
    void canBeReadAfterClose()
    {
        MessageQueue<int> queue;

        queue.push(5);
        queue.close();

        int message = 0;

        QVERIFY(queue.waitAndPop(message));
        QCOMPARE(message, 5);

        QVERIFY(!queue.waitAndPop(message));
    }

    // Zonder dit zou het programma blijven hangen bij het afsluiten
    void closeWakesAWaitingThread()
    {
        MessageQueue<int> queue;

        std::future<bool> result = std::async(std::launch::async, [&queue]()
        {
            int message = 0;
            return queue.waitAndPop(message);
        });

        QCOMPARE(
            result.wait_for(std::chrono::milliseconds(50)),
            std::future_status::timeout
            );

        queue.close();

        QVERIFY(!result.get());
    }

    void losesNothingBetweenThreads()
    {
        constexpr int messageCount = 10000;

        MessageQueue<int> queue;
        std::vector<int> received;

        std::thread worker([&]()
        {
            int message = 0;

            while (queue.waitAndPop(message))
            {
                received.push_back(message);
            }
        });

        for (int i = 0; i < messageCount; ++i)
        {
            queue.push(i);
        }

        queue.close();
        worker.join();

        QCOMPARE(received.size(), static_cast<std::size_t>(messageCount));

        for (int i = 0; i < messageCount; ++i)
        {
            QCOMPARE(received[i], i);
        }
    }
};
} // namespace Tests

QTEST_GUILESS_MAIN(Tests::MessageQueueTest)
#include "tst_messagequeue.moc"
