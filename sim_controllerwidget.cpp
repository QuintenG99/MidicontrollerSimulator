#include "sim_controllerwidget.h"
#include "ui_sim_controllerwidget.h"

#include <QGridLayout>
#include <QVBoxLayout>

#include "sim_lcdwidget.h"
#include "sim_buttonwidget.h"
#include "sim_bankwidget.h"


Sim_ControllerWidget::Sim_ControllerWidget(
    const IDManager& idManager,
    QWidget* parent
    )
    : QWidget(parent),
    idManager(idManager),
    lcd(idManager.getID(ElementType::LCD, 1)),
    bank(
        idManager.getID(ElementType::BANK, 1),
        1,
        createDemoBankConfig(idManager)
        ),
    ui(new Ui::Sim_ControllerWidget)
{
    ui->setupUi(this);

    createButtons();

    setupComponents();
}


Sim_ControllerWidget::~Sim_ControllerWidget()
{
    delete ui;
}


BankConfig Sim_ControllerWidget::createDemoBankConfig(
    const IDManager& idManager
    )
{
    BankConfig configuration;

    configuration.id = idManager.getID(
        ElementType::BANK,
        1
        );

    for (uint8_t position = 0; position < 8; ++position)
    {
        configuration.activeEncoders[position] = true;

        configuration.encoders[position].id =
            idManager.getID(
                ElementType::ENCODER,
                position + 1
                );
    }

    return configuration;
}


void Sim_ControllerWidget::createButtons()
{
    for (uint8_t i = 0; i < buttons.size(); ++i)
    {
        buttons[i] = std::make_unique<Sim_Button>(
            idManager.getID(
                ElementType::BUTTON,
                65 + i
                )
            );
    }
}


void Sim_ControllerWidget::setupComponents()
{
    // LCD

    lcdWidget = new Sim_LcdWidget(
        lcd,
        ui->lcdContainer
        );

    ui->lcdLayout->addWidget(lcdWidget);


    // BUTTONS

    // Multifunction button

    buttonWidgets[0] = new Sim_ButtonWidget(
        *buttons[0],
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


    // Eight metallic buttons

    for (uint8_t i = 1; i < buttons.size(); ++i)
    {
        buttonWidgets[i] = new Sim_ButtonWidget(
            *buttons[i],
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


    // ENCODERS

    bankWidget = new Sim_BankWidget(
        bank,
        idManager,
        ui->encoderContainer
        );

    ui->encoderLayout->addWidget(bankWidget);
}


uint16_t Sim_ControllerWidget::getLcdID() const
{
    return idManager.getID(
        ElementType::LCD,
        1
        );
}


uint16_t Sim_ControllerWidget::getBankID() const
{
    return bank.getID();
}