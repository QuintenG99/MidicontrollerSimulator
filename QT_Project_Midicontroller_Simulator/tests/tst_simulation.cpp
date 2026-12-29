#include <QtTest>

#include "sim_bank.h"
#include "sim_button.h"
#include "sim_encoder.h"

namespace Tests
{
using namespace Configuration;
using namespace Midi;
using namespace Simulation;

class SimulationTest : public QObject
{
    Q_OBJECT

private:
    // Een encoder van 10 tot 50 op CC-nummer 20
    static EncoderConfig createEncoderConfig()
    {
        EncoderConfig configuration;

        configuration.midiNote = 20;
        configuration.minMidiCCValue = 10;
        configuration.maxMidiCCValue = 50;

        return configuration;
    }

    static ButtonConfig createButtonConfig(ButtonMode mode)
    {
        ButtonConfig configuration;

        configuration.active = true;
        configuration.midiNote = 36;
        configuration.mode = mode;

        return configuration;
    }

private slots:
    void encoderStopsAtItsLimits()
    {
        Sim_Encoder encoder(createEncoderConfig());

        QCOMPARE(encoder.getValue(), 10);
        QVERIFY(!encoder.rotate(-1));

        QVERIFY(encoder.rotate(1000));
        QCOMPARE(encoder.getValue(), 50);

        // Geen wijziging, dus geen dubbel MIDI-bericht
        QVERIFY(!encoder.rotate(1));
    }

    void encoderCreatesItsMessage()
    {
        Sim_Encoder encoder(createEncoderConfig());
        encoder.rotate(5);

        const std::optional<MidiMessage> message = encoder.createMessage();

        QVERIFY(message.has_value());
        QCOMPARE(message->getType(), MidiMessageType::ControlChange);
        QCOMPARE(message->getNumber(), 20);
        QCOMPARE(message->getValue(), 15);
    }

    void encoderWithoutNumberSendsNothing()
    {
        const Sim_Encoder encoder{EncoderConfig()};

        QVERIFY(!encoder.createMessage().has_value());
    }

    void ledsShowTheValue()
    {
        Sim_Encoder encoder(createEncoderConfig());
        QCOMPARE(encoder.getLitLedCount(12), 0);

        encoder.rotate(20);
        QCOMPARE(encoder.getLitLedCount(12), 6);

        encoder.rotate(20);
        QCOMPARE(encoder.getLitLedCount(12), 12);
    }

    void momentaryButtonStopsAtRelease()
    {
        Sim_Button button(createButtonConfig(ButtonMode::MOMENTARY));

        QCOMPARE(button.press()->getType(), MidiMessageType::NoteOn);
        QCOMPARE(button.release()->getType(), MidiMessageType::NoteOff);
    }

    void onOffButtonStopsAtSecondPress()
    {
        Sim_Button button(createButtonConfig(ButtonMode::ON_OFF));

        QCOMPARE(button.press()->getType(), MidiMessageType::NoteOn);
        QVERIFY(!button.release().has_value());
        QCOMPARE(button.press()->getType(), MidiMessageType::NoteOff);
    }

    // Om een Bank Reset ongedaan te maken is een kopie nodig die niet mee verandert met het origineel
    void copyOfBankIsIndependent()
    {
        BankConfig configuration;
        configuration.activeEncoders[0] = true;
        configuration.encoders[0] = createEncoderConfig();

        Sim_Bank bank(1, 1, configuration);
        bank.getEncoder(0)->rotate(20);

        const Sim_Bank copy(bank);
        QVERIFY(bank.resetEncoder(0));

        QCOMPARE(bank.getEncoder(0)->getValue(), 10);
        QCOMPARE(copy.getEncoder(0)->getValue(), 30);
    }
};
} // namespace Tests

QTEST_GUILESS_MAIN(Tests::SimulationTest)
#include "tst_simulation.moc"
