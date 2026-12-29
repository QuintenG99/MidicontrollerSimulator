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
    // nullptr als er geen bank geüpload is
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

    // Toont een andere bank op dezelfde acht draaiknoppen
    void showBank(Sim_Bank* newBank);

    // Laat de leds branden volgens de waarden van de encoders
    void refreshLeds();

    // De naam van de encoder, of "Encoder 1" als hij geen naam heeft
    static QString getEncoderName(const Sim_Encoder& encoder, uint8_t position);

    // De naam van de knop, of de naam van zijn encoder gevolgd door "button"
    static QString getButtonName(Sim_Encoder& encoder, uint8_t position);

signals:

    void encoderRotated(uint16_t id, int steps);
    void encoderButtonPressed(const Sim_Button& button, const QString& name);
    void midiMessageCreated(const QString& sourceName, const Midi::MidiMessage& message);
};
} // namespace Simulation

#endif // SIM_BANKWIDGET_H