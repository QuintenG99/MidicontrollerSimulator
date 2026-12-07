#ifndef SIM_BANKWIDGET_H
#define SIM_BANKWIDGET_H

#include <QWidget>
#include <array>
#include <cstdint>

#include "sim_bank.h"
#include "sim_encoderwidget.h"

class Sim_BankWidget : public QWidget
{
    Q_OBJECT

private:
    // Bank reference
    Sim_Bank& bank;

    // Encoder widgets
    std::array<Sim_EncoderWidget*, 8> encoderWidgets{};

public:
    // Constructor
    explicit Sim_BankWidget(
        Sim_Bank& bank,
        QWidget* parent = nullptr
        );

    // Getters
    uint16_t getID() const;
    uint8_t getBankNumber() const;

    Sim_EncoderWidget* getEncoderWidget(uint8_t position);

signals:
    // Forward encoder rotation
    void encoderRotated(uint16_t id, int steps);
};

#endif // SIM_BANKWIDGET_H