#include "sim_bankwidget.h"

#include <QGridLayout>

// Constructor
Sim_BankWidget::Sim_BankWidget(
    Sim_Bank& bank,
    QWidget* parent
    )
    : QWidget(parent),
    bank(bank)
{
    QGridLayout* layout = new QGridLayout(this);

    layout->setSpacing(15);
    layout->setContentsMargins(10, 10, 10, 10);

    // Create active encoder widgets
    for (uint8_t position = 0; position < encoderWidgets.size(); ++position)
    {
        Sim_Encoder* encoder = bank.getEncoder(position);

        if (encoder == nullptr)
        {
            continue;
        }

        // Create encoder widget
        Sim_EncoderWidget* encoderWidget =
            new Sim_EncoderWidget(*encoder, this);

        encoderWidgets[position] = encoderWidget;

        // Connect encoder rotation signal
        connect(
            encoderWidget,
            &Sim_EncoderWidget::encoderRotated,
            this,
            &Sim_BankWidget::encoderRotated
            );

        // Add widget to 2x4 grid
        int row = position / 4;
        int column = position % 4;

        layout->addWidget(
            encoderWidget,
            row,
            column,
            Qt::AlignCenter
            );
    }

    setLayout(layout);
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

Sim_EncoderWidget* Sim_BankWidget::getEncoderWidget(uint8_t position)
{
    if (position >= encoderWidgets.size())
    {
        return nullptr;
    }

    return encoderWidgets[position];
}