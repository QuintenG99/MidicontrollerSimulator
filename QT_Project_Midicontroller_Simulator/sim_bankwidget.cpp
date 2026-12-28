#include "sim_bankwidget.h"

#include <QGridLayout>
#include <QWidget>
#include <QSizePolicy>

#include "sim_ledring.h"

namespace
{
class Sim_EncoderUnitWidget : public QWidget
{
public:

    Sim_EncoderUnitWidget(
        Sim_Encoder& encoder,
        uint16_t ledRingID,
        uint8_t ledRingNumber,
        Sim_LedManager* ledManager,
        Sim_EncoderWidget*& encoderWidget,
        Sim_Ledring*& ledRingWidget,
        QWidget* parent = nullptr
        )
        : QWidget(parent)
    {
        setMinimumSize(125, 125);
        setMaximumSize(170, 170);

        auto* layout = new QGridLayout(this);

        layout->setContentsMargins(0, 0, 0, 0);

        // LED ring
        ledRingWidget = new Sim_Ledring(
            ledRingID,
            ledManager,
            this
            );

        ledRingWidget->setMinimumSize(125, 125);
        ledRingWidget->setMaximumSize(160, 160);

        // Encoder
        encoderWidget = new Sim_EncoderWidget(
            encoder,
            this
            );

        encoderWidget->setMinimumSize(100, 100);
        encoderWidget->setMaximumSize(140, 140);

        encoderWidget->setAttribute(
            Qt::WA_TranslucentBackground
            );

        encoderWidget->setAutoFillBackground(false);

        // Overlay both widgets
        layout->addWidget(
            ledRingWidget,
            0,
            0,
            Qt::AlignCenter
            );

        layout->addWidget(
            encoderWidget,
            0,
            0,
            Qt::AlignCenter
            );
    }
};
}

// Constructor
Sim_BankWidget::Sim_BankWidget(
    Sim_Bank& bank,
    const IDManager& idManager,
    QWidget* parent
    )
    : QWidget(parent),
    bank(bank),
    idManager(idManager)
{
    auto* layout = new QGridLayout(this);

    layout->setSpacing(8);
    layout->setContentsMargins(5, 5, 5, 5);

    for (uint8_t position = 0; position < encoderWidgets.size(); ++position)
    {
        Sim_Encoder* encoder = bank.getEncoder(position);

        if (encoder == nullptr)
        {
            continue;
        }

        // Create LED manager
        ledManagers[position] =
            std::make_unique<Sim_LedManager>(
                position + 1
                );

        // Create encoder and LED ring assembly
        auto* encoderUnit = new Sim_EncoderUnitWidget(
            *encoder,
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

        // Forward encoder rotation
        connect(
            encoderWidgets[position],
            &Sim_EncoderWidget::encoderRotated,
            this,
            &Sim_BankWidget::encoderRotated
            );

        // Forward MIDI messages together with the encoder name
        connect(
            encoderWidgets[position],
            &Sim_EncoderWidget::midiMessageCreated,
            this,
            [this, encoder, position](const MidiMessage& message)
            {
                QString sourceName = QString::fromStdString(encoder->getName());

                if (sourceName.isEmpty())
                {
                    sourceName = QString("Encoder %1").arg(position + 1);
                }

                emit midiMessageCreated(sourceName, message);
            }
            );

        // 2 × 4 grid
        int row = position / 4;
        int column = position % 4;

        layout->addWidget(
            encoderUnit,
            row,
            column,
            Qt::AlignCenter
            );
    }
}

// Getters
uint16_t Sim_BankWidget::getID() const
{
    return bank.getID();
}

uint8_t Sim_BankWidget::getBankNumber() const
{
    return bank.getBankNumber();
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