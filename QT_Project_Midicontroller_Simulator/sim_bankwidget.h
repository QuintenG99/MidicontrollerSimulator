#ifndef SIM_BANKWIDGET_H
#define SIM_BANKWIDGET_H

#include <QWidget>
#include <array>
#include <cstdint>
#include <memory>

#include "sim_bank.h"
#include "sim_encoderwidget.h"
#include "sim_ledmanager.h"
#include "idmanager.h"

namespace Simulation
{
class Sim_Ledring;

class Sim_BankWidget : public QWidget
{
    Q_OBJECT

private:

    // Vereiste 46: useful usage of nullptr
    // Voor de eerste upload bestaat er nog geen bank, maar de 8 encoders moeten wel al getekend worden.
    // nullptr betekent hier "geen bank": de widget controleert dat en laat dan alle leds uit.
    // nullptr when no bank is uploaded
    Sim_Bank* bank;
    const Configuration::IDManager& idManager;

    std::array<Sim_EncoderWidget*, 8> encoderWidgets{};

    std::array<std::unique_ptr<Sim_LedManager>, 8> ledManagers;

    std::array<Sim_Ledring*, 8> ledRingWidgets{};

    void pressEncoderButton(uint8_t position);

public:

    explicit Sim_BankWidget(
        Sim_Bank* bank,
        const Configuration::IDManager& idManager,
        QWidget* parent = nullptr
        );

    uint16_t getID() const;
    uint8_t getBankNumber() const;

    Sim_EncoderWidget* getEncoderWidget(uint8_t position);

    // Show another bank on the same eight knobs
    void showBank(Sim_Bank* newBank);

    // Light the LEDs according to the encoder values
    void refreshLeds();

    // The name of the encoder, or "Encoder 1" when it has no name
    static QString getEncoderName(const Sim_Encoder& encoder, uint8_t position);

    // The name of the button, or the name of its encoder followed by "button"
    static QString getButtonName(Sim_Encoder& encoder, uint8_t position);

signals:

    void encoderRotated(uint16_t id, int steps);
    void encoderButtonPressed(const Sim_Button& button, const QString& name);
    void midiMessageCreated(const QString& sourceName, const Midi::MidiMessage& message);
};
} // namespace Simulation

#endif // SIM_BANKWIDGET_H