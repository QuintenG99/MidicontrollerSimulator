#include "sim_controllerwidget.h"
#include "ui_sim_controllerwidget.h"

#include "sim_lcdwidget.h"
#include "sim_buttonwidget.h"
#include "sim_bankwidget.h"

#include <QGridLayout>
#include <QVBoxLayout>

namespace Simulation
{
using namespace Configuration;
using namespace Midi;

// ============================================================
// CONSTRUCTOR
// ============================================================

Sim_ControllerWidget::Sim_ControllerWidget(
    Sim_Controller& controller,
    const IDManager& idManager,
    QWidget* parent
    )
    : QWidget(parent)
    // Vereiste 25: member initialization in constructors (the stuff behind a colon)
    // controller en idManager zijn referenties. Een referentie moet meteen bij het aanmaken naar een object verwijzen,
    // dus ze moeten hier achter de dubbele punt staan. In de body van de constructor zou het niet compileren.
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

// Vereiste 24: at least 2 destructors
// De destructor verwijdert de getekende onderdelen (LCD, knoppen, encoders) en het ui-object.
// ui is geen QWidget en heeft dus geen Qt-parent die het opruimt: zonder deze delete is er een geheugenlek.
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
    // Vereiste 42: dynamic memory removing (delete or kill children)
    // Voor elke upload worden de oude widgets verwijderd, anders komen de nieuwe erbij te staan en lekt er geheugen.
    // Bij delete bankWidget verwijdert Qt ook al zijn children: de 8 encoders en ledringen.
    // De pointers worden daarna nullptr, zodat een tweede delete geen kwaad kan.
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
        // Vereiste 41: dynamic memory allocation (new)
        // De widget moet blijven bestaan nadat setupComponents() klaar is, dus een lokale variabele is niet genoeg.
        // Bij elke upload wordt hij verwijderd en opnieuw gemaakt. ui->lcdContainer is de parent en dus de eigenaar.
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
            4
            );

        connectButton(buttonWidgets[0], *multifunctionButton, "Multifunctional");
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
            column
            );

        connectButton(buttonWidgets[i], *button, QString("Button %1").arg(i));
    }


    // ========================================================
    // ENCODERS
    // ========================================================

    // The controller always has eight encoders, also without an uploaded bank.

    bankWidget = new Sim_BankWidget(
        controller.getBank(controller.getCurrentBankNumber()),
        idManager,
        ui->encoderContainer
        );

    ui->encoderLayout->addWidget(bankWidget);

    connect(
        bankWidget,
        &Sim_BankWidget::midiMessageCreated,
        this,
        &Sim_ControllerWidget::midiMessageCreated);

    connect(
        bankWidget,
        &Sim_BankWidget::encoderRotated,
        this,
        &Sim_ControllerWidget::endUndo
        );

    connect(
        bankWidget,
        &Sim_BankWidget::encoderButtonPressed,
        this,
        [this](const Sim_Button& button, const QString& name)
        {
            endUndo();
            showButtonStatus(button, name);
        }
        );

    showBankName();
}


// ============================================================
// RESIZE
// ============================================================

void Sim_ControllerWidget::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);

    // The front panel of the real controller is 2.5 times wider than high.
    QSize panelSize = QSize(250, 100).scaled(size(), Qt::KeepAspectRatio);

    QRect panel(QPoint(0, 0), panelSize);

    panel.moveCenter(rect().center());

    ui->controllerFrame->setGeometry(panel);
}


// ============================================================
// BUTTON MESSAGES
// ============================================================

void Sim_ControllerWidget::connectButton(
    Sim_ButtonWidget* buttonWidget,
    const Sim_Button& button,
    const QString& defaultName
    )
{
    connect(
        buttonWidget,
        &Sim_ButtonWidget::midiMessageCreated,
        this,
        [this, &button, defaultName](const MidiMessage& message)
        {
            const QString name = getButtonName(button, defaultName);

            showButtonStatus(button, name);

            emit midiMessageCreated(name, message);
        }
        );

    connect(
        buttonWidget,
        &Sim_ButtonWidget::buttonStateChanged,
        this,
        [this, &button](uint16_t, Sim_ButtonState state)
        {
            if (state == Sim_ButtonState::PRESSED)
            {
                runBankFunction(button);
            }
        }
        );
}


QString Sim_ControllerWidget::getButtonName(
    const Sim_Button& button,
    const QString& defaultName
    )
{
    if (button.getName().empty())
    {
        return defaultName;
    }

    return QString::fromStdString(button.getName());
}


void Sim_ControllerWidget::sendNoteOff(Sim_Button& button, const QString& name)
{
    const std::optional<MidiMessage> message = button.stopNote();

    if (message.has_value())
    {
        showButtonStatus(button, name);

        emit midiMessageCreated(name, *message);
    }
}


void Sim_ControllerWidget::stopNotes()
{
    // General buttons
    for (uint8_t number = 1; number <= buttonWidgets.size(); ++number)
    {
        Sim_Button* button = controller.getButton(number);

        if (button != nullptr)
        {
            const QString defaultName =
                number == 9 ? QString("Multifunctional")
                            : QString("Button %1").arg(number);

            sendNoteOff(*button, getButtonName(*button, defaultName));
        }
    }

    // Buttons inside the encoders
    for (uint8_t number = 1; number <= controller.getBankCount(); ++number)
    {
        for (uint8_t position = 0; position < 8; ++position)
        {
            Sim_Encoder* encoder = controller.getBank(number)->getEncoder(position);

            if (encoder != nullptr && encoder->getButton() != nullptr)
            {
                sendNoteOff(
                    *encoder->getButton(),
                    Sim_BankWidget::getButtonName(*encoder, position)
                    );
            }
        }
    }
}


// ============================================================
// BANK FUNCTIONS
// ============================================================

void Sim_ControllerWidget::runBankFunction(const Sim_Button& button)
{
    if (!button.isActive())
    {
        return;
    }

    if (button.getFunction() == ButtonFunction::BANK_RESET)
    {
        resetBanks(button);
        return;
    }

    endUndo();

    if (button.getFunction() == ButtonFunction::BANK_CHANGE)
    {
        const std::optional<uint8_t> targetBank = button.getTargetBank();

        if (targetBank.has_value() && controller.changeBank(*targetBank))
        {
            bankWidget->showBank(controller.getBank(*targetBank));

            showBankName();
        }
    }
}


// Set the encoders to their lowest value. A second press directly after it restores them.
void Sim_ControllerWidget::resetBanks(const Sim_Button& button)
{
    const EncoderValues oldValues = getEncoderValues();

    if (controller.restoreBanks())
    {
        // The restored banks are new objects
        bankWidget->showBank(
            controller.getBank(controller.getCurrentBankNumber())
            );

        sendChangedValues(oldValues);
        showResetText("Reset undone");
        return;
    }

    controller.saveBanks();

    for (uint8_t number = 1; number <= controller.getBankCount(); ++number)
    {
        if (!button.resetsBank(number, controller.getCurrentBankNumber()))
        {
            continue;
        }

        for (uint8_t position = 0; position < 8; ++position)
        {
            controller.getBank(number)->resetEncoder(position);
        }
    }

    bankWidget->refreshLeds();

    if (sendChangedValues(oldValues))
    {
        showResetText("Bank reset");
    }
    else
    {
        // Nothing has changed, so there is nothing to undo
        endUndo();
    }
}


void Sim_ControllerWidget::endUndo()
{
    controller.forgetSavedBanks();

    showResetText("");
}


Sim_ControllerWidget::EncoderValues Sim_ControllerWidget::getEncoderValues() const
{
    EncoderValues values{};

    for (uint8_t number = 1; number <= controller.getBankCount(); ++number)
    {
        for (uint8_t position = 0; position < 8; ++position)
        {
            const Sim_Encoder* encoder =
                controller.getBank(number)->getEncoder(position);

            if (encoder != nullptr)
            {
                values[number - 1][position] = encoder->getValue();
            }
        }
    }

    return values;
}


bool Sim_ControllerWidget::sendChangedValues(const EncoderValues& oldValues)
{
    bool changed = false;

    for (uint8_t number = 1; number <= controller.getBankCount(); ++number)
    {
        for (uint8_t position = 0; position < 8; ++position)
        {
            const Sim_Encoder* encoder =
                controller.getBank(number)->getEncoder(position);

            if (encoder == nullptr ||
                encoder->getValue() == oldValues[number - 1][position])
            {
                continue;
            }

            changed = true;

            const std::optional<MidiMessage> message = encoder->createMessage();

            if (message.has_value())
            {
                emit midiMessageCreated(
                    Sim_BankWidget::getEncoderName(*encoder, position),
                    *message
                    );
            }
        }
    }

    return changed;
}


// The third LCD line tells what the last Bank Reset did
void Sim_ControllerWidget::showResetText(const std::string& text)
{
    Sim_Lcd* lcd = controller.getLcd();

    if (lcd == nullptr || lcdWidget == nullptr)
    {
        return;
    }

    lcd->setLine(3, text);

    lcdWidget->refresh();
}


// Show the current bank on the first LCD line
void Sim_ControllerWidget::showBankName()
{
    Sim_Lcd* lcd = controller.getLcd();

    const Sim_Bank* bank =
        controller.getBank(controller.getCurrentBankNumber());

    if (lcd == nullptr || lcdWidget == nullptr || bank == nullptr)
    {
        return;
    }

    std::string text = "Bank " + std::to_string(bank->getBankNumber());

    if (!bank->getName().empty())
    {
        text += ": " + bank->getName();
    }

    lcd->setLine(1, text);

    lcdWidget->refresh();
}


// Show on the last LCD line whether an On/Off button is on
void Sim_ControllerWidget::showButtonStatus(
    const Sim_Button& button,
    const QString& name
    )
{
    Sim_Lcd* lcd = controller.getLcd();

    if (button.getMode() != ButtonMode::ON_OFF ||
        lcd == nullptr ||
        lcdWidget == nullptr)
    {
        return;
    }

    QString text = name.left(15) + (button.isNoteOn() ? ": ON" : ": OFF");

    lcd->setLine(lcd->getRowCount(), text.toStdString());

    lcdWidget->refresh();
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
    const Sim_Bank* bank =
        controller.getBank(controller.getCurrentBankNumber());

    if (bank == nullptr)
    {
        return 0;
    }

    return bank->getID();
}
} // namespace Simulation
