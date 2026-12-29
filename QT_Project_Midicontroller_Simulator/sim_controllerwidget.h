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
    // Centraal simulatiemodel
    Sim_Controller& controller;

    const Configuration::IDManager& idManager;

    // UI
    Ui::Sim_ControllerWidget* ui = nullptr;

    // Zichtbare widgets
    Sim_LcdWidget* lcdWidget = nullptr;
    Sim_BankWidget* bankWidget = nullptr;

    std::array<Sim_ButtonWidget*, 9> buttonWidgets{};

    // Beheer van de onderdelen
    void setupComponents();
    void connectButton(Sim_ButtonWidget* buttonWidget, const Sim_Button& button, const QString& defaultName);
    void showButtonStatus(const Sim_Button& button, const QString& name);

    // Bankfuncties van de knoppen
    void runBankFunction(const Sim_Button& button);
    void resetBanks(const Sim_Button& button);

    // De vorige waarden kunnen alleen meteen na de reset hersteld worden
    void endUndo();

    // De waarde van elke encoder: eerst de bank, dan de positie
    using EncoderValues = std::array<std::array<uint8_t, 8>, 8>;

    EncoderValues getEncoderValues() const;
    // Stuurt de waarde van elke encoder die veranderd is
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

    // Beheer van de weergave
    void clearVisualisation();
    void refreshFromController();

    // Stuurt een Note Off voor elke knop die nog aan staat
    void stopNotes();

    // Getters
    uint16_t getLcdID() const;
    uint16_t getBankID() const;

protected:
    // Behoud de verhoudingen van de echte controller
    void resizeEvent(QResizeEvent* event) override;

signals:
    void midiMessageCreated(const QString& sourceName, const Midi::MidiMessage& message);
};
} // namespace Simulation

#endif // SIM_CONTROLLERWIDGET_H