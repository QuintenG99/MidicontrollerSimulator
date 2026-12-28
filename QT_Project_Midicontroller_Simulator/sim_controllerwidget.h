#ifndef SIM_CONTROLLERWIDGET_H
#define SIM_CONTROLLERWIDGET_H

#include <QWidget>
#include <array>

#include "idmanager.h"
#include "sim_controller.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Sim_ControllerWidget;
}
QT_END_NAMESPACE

namespace Simulation
{
class Sim_LcdWidget;
class Sim_ButtonWidget;
class Sim_BankWidget;

// Vereiste 56: meaningful usage of a GUI (not just a screen that shows some text and a textfield)
// De interface is een bedienbare kopie van mijn echte controller: je draait aan encoders en drukt op knoppen met de muis.
// De ledringen, de LCD en de MIDI-monitor tonen meteen het resultaat.
class Sim_ControllerWidget : public QWidget
{
    Q_OBJECT

private:
    // Central simulation model
    Sim_Controller& controller;

    const Configuration::IDManager& idManager;

    // UI
    Ui::Sim_ControllerWidget* ui = nullptr;

    // Visual widgets
    Sim_LcdWidget* lcdWidget = nullptr;
    Sim_BankWidget* bankWidget = nullptr;

    std::array<Sim_ButtonWidget*, 9> buttonWidgets{};

    // Component management
    void setupComponents();
    void connectButton(Sim_ButtonWidget* buttonWidget, const Sim_Button& button, const QString& defaultName);
    void showButtonStatus(const Sim_Button& button, const QString& name);

    // Bank functions of the buttons
    void runBankFunction(const Sim_Button& button);
    void resetBanks(const Sim_Button& button);

    // The previous values can only be restored directly after the reset
    void endUndo();

    // The value of each encoder: first the bank, then the position
    using EncoderValues = std::array<std::array<uint8_t, 8>, 8>;

    EncoderValues getEncoderValues() const;
    // Send the value of every encoder that has changed
    bool sendChangedValues(const EncoderValues& oldValues);

    void sendNoteOff(Sim_Button& button, const QString& name);
    void showBankName();
    void showResetText(const std::string& text);

    static QString getButtonName(const Sim_Button& button, const QString& defaultName);

public:
    explicit Sim_ControllerWidget(
        Sim_Controller& controller,
        const Configuration::IDManager& idManager,
        QWidget* parent = nullptr
        );

    ~Sim_ControllerWidget();

    // Visualisation management
    void clearVisualisation();
    void refreshFromController();

    // Send a Note Off for every button that is still on
    void stopNotes();

    // Getters
    uint16_t getLcdID() const;
    uint16_t getBankID() const;

protected:
    // Keep the proportions of the real controller
    void resizeEvent(QResizeEvent* event) override;

signals:
    void midiMessageCreated(const QString& sourceName, const Midi::MidiMessage& message);
};
} // namespace Simulation

#endif // SIM_CONTROLLERWIDGET_H