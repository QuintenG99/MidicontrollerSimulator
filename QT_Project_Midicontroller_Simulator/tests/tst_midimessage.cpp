#include <QtTest>

#include <stdexcept>

#include "midimessage.h"

namespace Tests
{
using namespace Midi;

// Vereiste 53: test-driven development (= written test plan or unit tests)
// Deze tests controleren de regels van MIDI: kanaal 1 tot 16, nummer en waarde 0 tot 127. Ze testen vooral de randen,
// want daar maak je het snelst een fout, bijvoorbeeld < in plaats van <=. Na elke wijziging zie ik zo meteen of er iets stuk is.
class MidiMessageTest : public QObject
{
    Q_OBJECT

private slots:
    void keepsItsData()
    {
        const MidiMessage message(MidiMessageType::NoteOn, 10, 36, 127);

        QCOMPARE(message.getType(), MidiMessageType::NoteOn);
        QCOMPARE(message.getChannel(), 10);
        QCOMPARE(message.getNumber(), 36);
        QCOMPARE(message.getValue(), 127);
    }

    // Elke rij hieronder voert checksLimits() één keer uit
    void checksLimits_data()
    {
        QTest::addColumn<int>("channel");
        QTest::addColumn<int>("number");
        QTest::addColumn<int>("value");
        QTest::addColumn<bool>("valid");

        QTest::newRow("lowest values") << 1 << 0 << 0 << true;
        QTest::newRow("highest values") << 16 << 127 << 127 << true;
        QTest::newRow("channel too low") << 0 << 60 << 60 << false;
        QTest::newRow("channel too high") << 17 << 60 << 60 << false;
        QTest::newRow("number too high") << 1 << 128 << 60 << false;
        QTest::newRow("value too high") << 1 << 60 << 128 << false;
    }

    void checksLimits()
    {
        QFETCH(int, channel);
        QFETCH(int, number);
        QFETCH(int, value);
        QFETCH(bool, valid);

        bool accepted = true;

        try
        {
            MidiMessage(
                MidiMessageType::ControlChange,
                static_cast<uint8_t>(channel),
                static_cast<uint8_t>(number),
                static_cast<uint8_t>(value)
                );
        }
        catch (const std::invalid_argument&)
        {
            accepted = false;
        }

        QCOMPARE(accepted, valid);
    }

    void defaultMessageIsValid()
    {
        const MidiMessage message;

        QCOMPARE(message.getChannel(), 1);
    }
};
} // namespace Tests

QTEST_GUILESS_MAIN(Tests::MidiMessageTest)
#include "tst_midimessage.moc"
