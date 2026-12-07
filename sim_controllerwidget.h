#ifndef SIM_CONTROLLERWIDGET_H
#define SIM_CONTROLLERWIDGET_H

#include <QWidget>
#include <array>
#include <memory>

#include "idmanager.h"
#include "sim_lcd.h"
#include "sim_bank.h"
#include "sim_button.h"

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
    const IDManager& idManager;

    Sim_Lcd lcd;
    Sim_Bank bank;

    std::array<std::unique_ptr<Sim_Button>, 9> buttons;

    Ui::Sim_ControllerWidget* ui = nullptr;

    Sim_LcdWidget* lcdWidget = nullptr;
    Sim_BankWidget* bankWidget = nullptr;

    std::array<Sim_ButtonWidget*, 9> buttonWidgets{};

    static BankConfig createDemoBankConfig(
        const IDManager& idManager
        );

    void createButtons();

    void setupComponents();

public:
    explicit Sim_ControllerWidget(
        const IDManager& idManager,
        QWidget* parent = nullptr
        );

    ~Sim_ControllerWidget();

    uint16_t getLcdID() const;

    uint16_t getBankID() const;
};

#endif // SIM_CONTROLLERWIDGET_H