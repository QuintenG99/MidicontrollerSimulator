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

class Sim_LcdWidget;
class Sim_ButtonWidget;
class Sim_BankWidget;

class Sim_ControllerWidget : public QWidget
{
    Q_OBJECT

private:
    // Central simulation model
    Sim_Controller& controller;

    const IDManager& idManager;

    // UI
    Ui::Sim_ControllerWidget* ui = nullptr;

    // Visual widgets
    Sim_LcdWidget* lcdWidget = nullptr;
    Sim_BankWidget* bankWidget = nullptr;

    std::array<Sim_ButtonWidget*, 9> buttonWidgets{};

    // Component management
    void setupComponents();

public:
    explicit Sim_ControllerWidget(
        Sim_Controller& controller,
        const IDManager& idManager,
        QWidget* parent = nullptr
        );

    ~Sim_ControllerWidget();

    // Visualisation management
    void clearVisualisation();
    void refreshFromController();

    // Getters
    uint16_t getLcdID() const;
    uint16_t getBankID() const;

signals:
    void midiMessageCreated(const QString& sourceName, const MidiMessage& message);
};

#endif // SIM_CONTROLLERWIDGET_H