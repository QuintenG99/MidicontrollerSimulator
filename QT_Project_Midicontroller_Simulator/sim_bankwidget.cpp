#include "sim_bankwidget.h"

#include <QGridLayout>
#include <QWidget>
#include <QSizePolicy>

#include "sim_ledring.h"

namespace Simulation
{
using namespace Configuration;
using namespace Midi;

namespace
{
class Sim_EncoderUnitWidget : public QWidget
{
public:

    Sim_EncoderUnitWidget(
        Sim_Encoder* encoder,
        uint16_t ledRingID,
        uint8_t ledRingNumber,
        Sim_LedManager* ledManager,
        Sim_EncoderWidget*& encoderWidget,
        Sim_Ledring*& ledRingWidget,
        QWidget* parent = nullptr
        )
        : QWidget(parent)
    {
        auto* layout = new QGridLayout(this);

        layout->setContentsMargins(0, 0, 0, 0);

        // Ledring
        ledRingWidget = new Sim_Ledring(
            ledRingID,
            ledManager,
            this
            );

        // Encoder
        encoderWidget = new Sim_EncoderWidget(
            encoder,
            this
            );

        encoderWidget->setAttribute(
            Qt::WA_TranslucentBackground
            );

        encoderWidget->setAutoFillBackground(false);

        // Leg beide widgets over elkaar
        layout->addWidget(
            ledRingWidget,
            0,
            0
            );

        layout->addWidget(
            encoderWidget,
            0,
            0
            );
    }
};
}

// Constructor
Sim_BankWidget::Sim_BankWidget(
    Sim_Bank* bank,
    const IDManager& idManager,
    QWidget* parent
    )
    : QWidget(parent),
    bank(bank),
    idManager(idManager)
{
    auto* layout = new QGridLayout(this);

    layout->setSpacing(2);
    layout->setContentsMargins(0, 0, 0, 0);

    for (uint8_t position = 0; position < encoderWidgets.size(); ++position)
    {
        // Een niet-actieve encoder wordt ook getekend, maar stuurt niets.
        Sim_Encoder* encoder =
            bank != nullptr ? bank->getEncoder(position) : nullptr;

        // Maak de ledbeheerder
        ledManagers[position] =
            std::make_unique<Sim_LedManager>(
                position + 1
                );

        // Maak het geheel van encoder en ledring
        auto* encoderUnit = new Sim_EncoderUnitWidget(
            encoder,
            idManager.getID(
                ElementType::LEDRING,
                position + 1
                ),
            position + 1,
            ledManagers[position].get(),
            encoderWidgets[position],
            ledRingWidgets[position],
            this
            );

        // Geef het draaien van de encoder door
        connect(
            encoderWidgets[position],
            &Sim_EncoderWidget::encoderRotated,
            this,
            &Sim_BankWidget::encoderRotated
            );

        connect(
            encoderWidgets[position],
            &Sim_EncoderWidget::encoderRotated,
            this,
            &Sim_BankWidget::refreshLeds
            );

        // Geef MIDI-berichten door samen met de naam van de encoder
        connect(
            encoderWidgets[position],
            &Sim_EncoderWidget::midiMessageCreated,
            this,
            // Vereiste 49: useful usage of a lambda function
            // Het signaal van de encoder bevat alleen het bericht. De lambda onthoudt via de capture welke positie erbij hoort
            // en voegt zo de naam toe voor de monitor. Zonder lambda waren er 8 aparte functies nodig, één per encoder.
            [this, position](const MidiMessage& message)
            {
                const Sim_Encoder* encoder = this->bank->getEncoder(position);

                emit midiMessageCreated(getEncoderName(*encoder, position), message);
            }
            );

        connect(
            encoderWidgets[position],
            &Sim_EncoderWidget::knobClicked,
            this,
            [this, position]()
            {
                pressEncoderButton(position);
            }
            );

        // Rooster van 2 × 4
        int row = position / 4;
        int column = position % 4;

        layout->addWidget(
            encoderUnit,
            row,
            column
            );
    }

    refreshLeds();
}

// Bankbeheer
void Sim_BankWidget::showBank(Sim_Bank* newBank)
{
    bank = newBank;

    for (uint8_t position = 0; position < encoderWidgets.size(); ++position)
    {
        encoderWidgets[position]->setEncoder(
            bank != nullptr ? bank->getEncoder(position) : nullptr
            );
    }

    refreshLeds();
}

// Encoderknoppen
void Sim_BankWidget::pressEncoderButton(uint8_t position)
{
    Sim_Encoder* encoder = bank != nullptr ? bank->getEncoder(position) : nullptr;

    if (encoder == nullptr || encoder->getButton() == nullptr)
    {
        return;
    }

    Sim_Button& button = *encoder->getButton();
    const QString name = getButtonName(*encoder, position);

    // Een klik drukt de knop in en laat hem meteen weer los
    const std::optional<MidiMessage> pressMessage = button.press();
    const std::optional<MidiMessage> releaseMessage = button.release();

    if (pressMessage.has_value())
    {
        emit midiMessageCreated(name, *pressMessage);
    }

    if (button.getFunction() == ButtonFunction::ENCODER_RESET &&
        bank->resetEncoder(position))
    {
        const std::optional<MidiMessage> resetMessage = encoder->createMessage();

        if (resetMessage.has_value())
        {
            emit midiMessageCreated(getEncoderName(*encoder, position), *resetMessage);
        }

        refreshLeds();
    }

    if (releaseMessage.has_value())
    {
        emit midiMessageCreated(name, *releaseMessage);
    }

    emit encoderButtonPressed(button, name);
}

// Bediening van de leds
void Sim_BankWidget::refreshLeds()
{
    for (uint8_t position = 0; position < ledManagers.size(); ++position)
    {
        Sim_LedManager& leds = *ledManagers[position];

        const Sim_Encoder* encoder =
            bank != nullptr ? bank->getEncoder(position) : nullptr;

        leds.turnOffAll();

        if (encoder != nullptr)
        {
            leds.setAllColor(bank->getEncoderColor(position));

            const uint8_t litLeds = encoder->getLitLedCount(leds.getLedCount());

            for (uint8_t ledNumber = 1; ledNumber <= litLeds; ++ledNumber)
            {
                leds.getLed(ledNumber)->turnOn();
            }
        }

        ledRingWidgets[position]->refresh();
    }
}

// Getters
uint16_t Sim_BankWidget::getID() const
{
    return bank != nullptr ? bank->getID() : 0;
}

uint8_t Sim_BankWidget::getBankNumber() const
{
    return bank != nullptr ? bank->getBankNumber() : 0;
}

QString Sim_BankWidget::getEncoderName(
    const Sim_Encoder& encoder,
    uint8_t position
    )
{
    if (encoder.getName().empty())
    {
        return QString("Encoder %1").arg(position + 1);
    }

    return QString::fromStdString(encoder.getName());
}

QString Sim_BankWidget::getButtonName(
    Sim_Encoder& encoder,
    uint8_t position
    )
{
    if (encoder.getButton() == nullptr || encoder.getButton()->getName().empty())
    {
        return getEncoderName(encoder, position) + " button";
    }

    return QString::fromStdString(encoder.getButton()->getName());
}

Sim_EncoderWidget* Sim_BankWidget::getEncoderWidget(
    uint8_t position
    )
{
    if (position >= encoderWidgets.size())
    {
        return nullptr;
    }

    return encoderWidgets[position];
}
} // namespace Simulation
