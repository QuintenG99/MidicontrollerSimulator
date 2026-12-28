#include "sim_controllerwidget.h"
#include "ui_sim_controllerwidget.h"

#include "sim_lcdwidget.h"
#include "sim_buttonwidget.h"
#include "sim_bankwidget.h"

#include <QGridLayout>
#include <QVBoxLayout>


// ============================================================
// CONSTRUCTOR
// ============================================================

Sim_ControllerWidget::Sim_ControllerWidget(
    Sim_Controller& controller,
    const IDManager& idManager,
    QWidget* parent
    )
    : QWidget(parent)
    , controller(controller)
    , idManager(idManager)
    , ui(new Ui::Sim_ControllerWidget)
{
    ui->setupUi(this);

    refreshFromController();
}


// ============================================================
// DESTRUCTOR
// ============================================================

Sim_ControllerWidget::~Sim_ControllerWidget()
{
    clearVisualisation();

    delete ui;
}


// ============================================================
// CLEAR VISUALISATION
// ============================================================

void Sim_ControllerWidget::clearVisualisation()
{
    // Remove LCD widget
    delete lcdWidget;
    lcdWidget = nullptr;

    // Remove bank widget
    delete bankWidget;
    bankWidget = nullptr;

    // Remove button widgets
    for (Sim_ButtonWidget*& buttonWidget : buttonWidgets)
    {
        delete buttonWidget;
        buttonWidget = nullptr;
    }
}


// ============================================================
// REFRESH VISUALISATION
// ============================================================

void Sim_ControllerWidget::refreshFromController()
{
    // Remove existing visual widgets
    clearVisualisation();

    // Rebuild visual widgets from the central controller
    setupComponents();
}


// ============================================================
// SETUP COMPONENTS
// ============================================================

void Sim_ControllerWidget::setupComponents()
{
    // ========================================================
    // LCD
    // ========================================================

    Sim_Lcd* lcd = controller.getLcd();

    if (lcd != nullptr)
    {
        lcdWidget = new Sim_LcdWidget(
            *lcd,
            ui->lcdContainer
            );

        ui->lcdLayout->addWidget(lcdWidget);
    }


    // ========================================================
    // BUTTONS
    // ========================================================

    // Multifunction button
    // Buttons 1 to 8 are the regular buttons (65 to 72 in Config).
    // Button 9 is the multifunction button (73 in Config).

    constexpr uint8_t multifunctionButtonNumber = 9;

    Sim_Button* multifunctionButton =
        controller.getButton(multifunctionButtonNumber);

    if (multifunctionButton != nullptr)
    {
        buttonWidgets[0] = new Sim_ButtonWidget(
            *multifunctionButton,
            ui->buttonContainer,
            Sim_ButtonWidget::VisualStyle::Multifunction
            );

        ui->buttonLayout->addWidget(
            buttonWidgets[0],
            0,
            0,
            1,
            4,
            Qt::AlignCenter
            );
    }


    // Eight metallic buttons

    for (uint8_t i = 1; i < buttonWidgets.size(); ++i)
    {
        Sim_Button* button = controller.getButton(i);

        if (button == nullptr)
        {
            continue;
        }

        buttonWidgets[i] = new Sim_ButtonWidget(
            *button,
            ui->buttonContainer,
            Sim_ButtonWidget::VisualStyle::Metallic
            );

        uint8_t position = i - 1;

        int row = 1 + position / 4;
        int column = position % 4;

        ui->buttonLayout->addWidget(
            buttonWidgets[i],
            row,
            column,
            Qt::AlignCenter
            );
    }


    // ========================================================
    // ENCODERS
    // ========================================================

    Sim_Bank* bank = controller.getBank(1);

    if (bank != nullptr)
    {
        bankWidget = new Sim_BankWidget(
            *bank,
            idManager,
            ui->encoderContainer
            );

        ui->encoderLayout->addWidget(bankWidget);

        connect(
            bankWidget,
            &Sim_BankWidget::midiMessageCreated,
            this,
            &Sim_ControllerWidget::midiMessageCreated);
    }
}


// ============================================================
// GETTERS
// ============================================================

uint16_t Sim_ControllerWidget::getLcdID() const
{
    return idManager.getID(
        ElementType::LCD,
        1
        );
}


uint16_t Sim_ControllerWidget::getBankID() const
{
    const Sim_Bank* bank = controller.getBank(1);

    if (bank == nullptr)
    {
        return 0;
    }

    return bank->getID();
}