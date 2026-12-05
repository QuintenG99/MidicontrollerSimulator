#include "buttonwidget.h"
#include "ui_buttonwidget.h"

#include <QComboBox>
#include <QSpinBox>
#include <QLabel>
#include <QLineEdit>
#include <QCheckBox>
#include <QSignalBlocker>
#include <QTabWidget>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QWidget>


ButtonWidget::ButtonWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ButtonWidget)
{
    ui->setupUi(this);


    // ========================================================
    // BUTTON SELECTION
    // ========================================================

    setupButtonSelection();


    // ========================================================
    // BUTTON NAMES
    // ========================================================

    setupButtonNames();


    // ========================================================
    // BANK RESET CONFIGURATION
    // ========================================================

    setupBankResetConfiguration();


    // ========================================================
    // BUTTON CONNECTIONS
    // ========================================================

    setupButtonConnections();


    // ========================================================
    // MULTIFUNCTIONAL BUTTON CONNECTIONS
    // ========================================================

    setupMultifunctionalButtonConnections();


    // ========================================================
    // INITIAL BUTTON STATES
    // ========================================================

    for (int i = 1; i <= 8; i++) {
        updateButtonState(i);
    }

    updateMultifunctionalButtonState();
}


ButtonWidget::~ButtonWidget()
{
    delete ui;
}


// ============================================================
// BUTTON SELECTION
// ============================================================

void ButtonWidget::setupButtonSelection()
{
    // REMOVE ALL INITIAL TABS

    while (ui->tabWidgetButtons->count() > 0) {
        ui->tabWidgetButtons->removeTab(0);
    }


    // CONNECT REGULAR BUTTON CHECKBOXES

    for (int i = 1; i <= 8; i++) {

        QCheckBox *checkbox =
            findChild<QCheckBox*>(
                QString("checkButton%1").arg(i)
                );

        if (!checkbox) {
            continue;
        }


        connect(checkbox,
                &QCheckBox::toggled,
                this,
                [this, i](bool active)
                {
                    updateButtonActiveState(i, active);
                });
    }


    // CONNECT MULTIFUNCTIONAL CHECKBOX

    connect(ui->checkMultifunctional,
            &QCheckBox::toggled,
            this,
            [this](bool active)
            {
                updateMultifunctionalActiveState(active);
            });


    // INITIAL TABS

    updateButtonTabs();
}


// UPDATE BUTTON TABS

void ButtonWidget::updateButtonTabs()
{
    // REMEMBER CURRENT TAB

    QWidget *currentPage = ui->tabWidgetButtons->currentWidget();


    // REMOVE EXISTING TABS

    while (ui->tabWidgetButtons->count() > 0) {
        ui->tabWidgetButtons->removeTab(0);
    }


    QWidget *firstActivePage = nullptr;


    // ADD ACTIVE REGULAR BUTTONS

    for (int i = 1; i <= 8; i++) {

        QCheckBox *checkbox =
            findChild<QCheckBox*>(
                QString("checkButton%1").arg(i)
                );

        QWidget *page =
            findChild<QWidget*>(
                QString("pageButton%1").arg(i)
                );


        if (!checkbox || !page) {
            continue;
        }


        if (!checkbox->isChecked()) {
            continue;
        }


        QLineEdit *nameEdit =
            findChild<QLineEdit*>(
                QString("lineEditButtonName%1").arg(i)
                );


        QString tabName;

        if (nameEdit) {
            tabName = nameEdit->text().trimmed();
        }


        if (tabName.isEmpty()) {
            tabName = "Button " + QString::number(i);
        }


        ui->tabWidgetButtons->addTab(
            page,
            tabName
            );


        if (!firstActivePage) {
            firstActivePage = page;
        }
    }


    // ADD MULTIFUNCTIONAL BUTTON

    if (ui->checkMultifunctional->isChecked()) {

        QWidget *page = ui->pageMultifunctional;

        QString tabName =
            ui->lineEditButtonNameMulti->text().trimmed();


        if (tabName.isEmpty()) {
            tabName = "Multifunctional";
        }


        ui->tabWidgetButtons->addTab(
            page,
            tabName
            );


        if (!firstActivePage) {
            firstActivePage = page;
        }
    }


    // RESTORE CURRENT TAB WHEN POSSIBLE

    int previousIndex =
        ui->tabWidgetButtons->indexOf(currentPage);


    if (previousIndex >= 0) {

        ui->tabWidgetButtons->setCurrentIndex(previousIndex);

    } else if (firstActivePage) {

        ui->tabWidgetButtons->setCurrentWidget(firstActivePage);
    }
}


// UPDATE REGULAR BUTTON ACTIVATION

void ButtonWidget::updateButtonActiveState(
    int buttonNumber,
    bool active)
{
    updateButtonTabs();

    emit buttonActiveChanged(buttonNumber, active);

    emit buttonConfigurationChanged(buttonNumber);
}


// UPDATE MULTIFUNCTIONAL BUTTON ACTIVATION

void ButtonWidget::updateMultifunctionalActiveState(bool active)
{
    updateButtonTabs();

    emit multifunctionalActiveChanged(active);

    emit multifunctionalConfigurationChanged();
}


// ============================================================
// BUTTON NAME MANAGEMENT
// ============================================================

void ButtonWidget::setupButtonNames()
{
    // REGULAR BUTTONS

    for (int i = 1; i <= 8; i++) {

        QLineEdit *nameEdit =
            findChild<QLineEdit*>(
                QString("lineEditButtonName%1").arg(i)
                );


        if (!nameEdit) {
            continue;
        }


        connect(nameEdit,
                &QLineEdit::textChanged,
                this,
                [this, i]()
                {
                    updateButtonTabName(i);

                    emit buttonConfigurationChanged(i);
                });


        updateButtonTabName(i);
    }


    // MULTIFUNCTIONAL BUTTON

    connect(ui->lineEditButtonNameMulti,
            &QLineEdit::textChanged,
            this,
            [this]()
            {
                updateMultifunctionalTabName();

                emit multifunctionalConfigurationChanged();
            });


    updateMultifunctionalTabName();
}


// UPDATE REGULAR BUTTON TAB NAME

void ButtonWidget::updateButtonTabName(int buttonNumber)
{
    QLineEdit *nameEdit =
        findChild<QLineEdit*>(
            QString("lineEditButtonName%1").arg(buttonNumber)
            );

    QWidget *page =
        findChild<QWidget*>(
            QString("pageButton%1").arg(buttonNumber)
            );


    if (!nameEdit || !page) {
        return;
    }


    QString name = nameEdit->text().trimmed();


    if (name.isEmpty()) {
        name = "Button " + QString::number(buttonNumber);
    }


    int tabIndex = ui->tabWidgetButtons->indexOf(page);


    if (tabIndex >= 0) {

        ui->tabWidgetButtons->setTabText(
            tabIndex,
            name
            );
    }
}


// UPDATE MULTIFUNCTIONAL TAB NAME

void ButtonWidget::updateMultifunctionalTabName()
{
    QString name =
        ui->lineEditButtonNameMulti->text().trimmed();


    if (name.isEmpty()) {
        name = "Multifunctional";
    }


    int tabIndex =
        ui->tabWidgetButtons->indexOf(
            ui->pageMultifunctional
            );


    if (tabIndex >= 0) {

        ui->tabWidgetButtons->setTabText(
            tabIndex,
            name
            );
    }
}


// ============================================================
// BUTTON CONNECTIONS
// ============================================================

void ButtonWidget::setupButtonConnections()
{
    for (int i = 1; i <= 8; i++) {

        QComboBox *functionCombo =
            findChild<QComboBox*>(
                QString("comboFunction%1").arg(i)
                );

        QComboBox *modeCombo =
            findChild<QComboBox*>(
                QString("comboMode%1").arg(i)
                );

        QComboBox *bankCombo =
            findChild<QComboBox*>(
                QString("comboTargetBank%1").arg(i)
                );

        QSpinBox *midiNoteSpin =
            findChild<QSpinBox*>(
                QString("spinMidiNote%1").arg(i)
                );


        if (!functionCombo || !modeCombo ||
            !bankCombo || !midiNoteSpin) {

            continue;
        }


        // FUNCTION CHANGED

        connect(functionCombo,
                qOverload<int>(&QComboBox::currentIndexChanged),
                this,
                [this, i]()
                {
                    updateButtonState(i);

                    emit buttonConfigurationChanged(i);
                });


        // MODE CHANGED

        connect(modeCombo,
                qOverload<int>(&QComboBox::currentIndexChanged),
                this,
                [this, i]()
                {
                    emit buttonConfigurationChanged(i);
                });


        // TARGET BANK CHANGED

        connect(bankCombo,
                qOverload<int>(&QComboBox::currentIndexChanged),
                this,
                [this, i]()
                {
                    emit buttonConfigurationChanged(i);
                });


        // MIDI NOTE CHANGED

        connect(midiNoteSpin,
                qOverload<int>(&QSpinBox::valueChanged),
                this,
                [this, i]()
                {
                    emit buttonConfigurationChanged(i);
                });
    }
}


// MULTIFUNCTIONAL BUTTON CONNECTIONS

void ButtonWidget::setupMultifunctionalButtonConnections()
{
    // FUNCTION CHANGED

    connect(ui->comboFunctionMulti,
            qOverload<int>(&QComboBox::currentIndexChanged),
            this,
            [this]()
            {
                updateMultifunctionalButtonState();

                emit multifunctionalConfigurationChanged();
            });


    // MODE CHANGED

    connect(ui->comboModeMulti,
            qOverload<int>(&QComboBox::currentIndexChanged),
            this,
            [this]()
            {
                emit multifunctionalConfigurationChanged();
            });


    // MIDI NOTE CHANGED

    connect(ui->spinMidiNoteMulti,
            qOverload<int>(&QSpinBox::valueChanged),
            this,
            [this]()
            {
                emit multifunctionalConfigurationChanged();
            });
}


// ============================================================
// BUTTON STATE MANAGEMENT
// ============================================================

void ButtonWidget::updateButtonState(int buttonNumber)
{
    QComboBox *functionCombo =
        findChild<QComboBox*>(
            QString("comboFunction%1").arg(buttonNumber)
            );

    QComboBox *modeCombo =
        findChild<QComboBox*>(
            QString("comboMode%1").arg(buttonNumber)
            );

    QComboBox *bankCombo =
        findChild<QComboBox*>(
            QString("comboTargetBank%1").arg(buttonNumber)
            );

    QLabel *modeLabel =
        findChild<QLabel*>(
            QString("labelMode%1").arg(buttonNumber)
            );

    QLabel *bankLabel =
        findChild<QLabel*>(
            QString("labelTargetBank%1").arg(buttonNumber)
            );


    if (!functionCombo || !modeCombo || !bankCombo) {
        return;
    }


    bool bankChange = functionCombo->currentIndex() == 1;


    // FORCE MOMENTARY FOR BANK CHANGE

    if (bankChange) {

        QSignalBlocker blocker(modeCombo);

        modeCombo->setCurrentIndex(0);
    }


    // MODE

    modeCombo->setEnabled(!bankChange);

    if (modeLabel) {
        modeLabel->setEnabled(!bankChange);
    }


    // TARGET BANK

    bankCombo->setEnabled(bankChange);

    if (bankLabel) {
        bankLabel->setEnabled(bankChange);
    }
}


// MULTIFUNCTIONAL BUTTON STATE

void ButtonWidget::updateMultifunctionalButtonState()
{
    bool bankReset =
        ui->comboFunctionMulti->currentIndex() == 1;


    // FORCE MOMENTARY FOR BANK RESET

    if (bankReset) {

        QSignalBlocker blocker(ui->comboModeMulti);

        ui->comboModeMulti->setCurrentIndex(0);
    }


    // MODE

    ui->comboModeMulti->setEnabled(!bankReset);

    ui->labelModeMulti->setEnabled(!bankReset);


    // BANK RESET CONFIGURATION VISIBILITY

    updateBankResetVisibility();
}


// ============================================================
// BANK RESET CONFIGURATION
// ============================================================

void ButtonWidget::setupBankResetConfiguration()
{
    // CREATE GROUP BOX

    QGroupBox *groupBankReset =
        new QGroupBox("Bank Reset Configuration",
                      ui->pageMultifunctional);

    groupBankReset->setObjectName("groupBankReset");


    // MAIN LAYOUT

    QVBoxLayout *mainLayout =
        new QVBoxLayout(groupBankReset);


    // CURRENT BANK CHECKBOX

    checkResetCurrentBank =
        new QCheckBox("Current Bank", groupBankReset);

    checkResetCurrentBank->setObjectName(
        "checkResetCurrentBank"
        );


    // ALL BANKS CHECKBOX

    checkResetAllBanks =
        new QCheckBox("All Banks", groupBankReset);

    checkResetAllBanks->setObjectName(
        "checkResetAllBanks"
        );


    mainLayout->addWidget(checkResetCurrentBank);

    mainLayout->addWidget(checkResetAllBanks);


    // INDIVIDUAL BANKS

    QGroupBox *individualGroup =
        new QGroupBox("Individual Banks", groupBankReset);

    individualGroup->setObjectName(
        "groupIndividualBanks"
        );


    QGridLayout *bankLayout =
        new QGridLayout(individualGroup);


    mainLayout->addWidget(individualGroup);


    // ADD INDIVIDUAL GROUP TO MAIN LAYOUT

    ui->layoutMultifunctional->insertWidget(
        1,
        groupBankReset
        );


    // CURRENT BANK CONNECTION

    connect(checkResetCurrentBank,
            &QCheckBox::toggled,
            this,
            [this](bool checked)
            {
                if (checked) {

                    QSignalBlocker blocker(checkResetAllBanks);

                    checkResetAllBanks->setChecked(false);
                }

                updateBankResetSelection();

                emit multifunctionalConfigurationChanged();
            });


    // ALL BANKS CONNECTION

    connect(checkResetAllBanks,
            &QCheckBox::toggled,
            this,
            [this](bool checked)
            {
                if (checked) {

                    QSignalBlocker blocker(checkResetCurrentBank);

                    checkResetCurrentBank->setChecked(false);
                }

                updateBankResetSelection();

                emit multifunctionalConfigurationChanged();
            });


    // INITIAL VISIBILITY

    groupBankReset->setVisible(false);


    // INITIAL SELECTION STATE

    updateBankResetSelection();
}


// UPDATE BANK RESET VISIBILITY

void ButtonWidget::updateBankResetVisibility()
{
    QGroupBox *groupBankReset =
        findChild<QGroupBox*>("groupBankReset");


    if (!groupBankReset) {
        return;
    }


    bool bankReset =
        ui->comboFunctionMulti->currentIndex() == 1;


    groupBankReset->setVisible(bankReset);
}


// UPDATE BANK RESET SELECTION

void ButtonWidget::updateBankResetSelection()
{
    bool specialSelection =
        checkResetCurrentBank->isChecked() ||
        checkResetAllBanks->isChecked();


    // ENABLE / DISABLE INDIVIDUAL BANKS

    for (QCheckBox *checkbox : bankResetCheckboxes) {

        checkbox->setEnabled(!specialSelection);
    }
}


// UPDATE INDIVIDUAL BANK CHECKBOXES

void ButtonWidget::updateBankResetBanks()
{
    QGroupBox *individualGroup =
        findChild<QGroupBox*>("groupIndividualBanks");


    if (!individualGroup) {
        return;
    }


    QGridLayout *bankLayout =
        qobject_cast<QGridLayout*>(
            individualGroup->layout()
            );


    if (!bankLayout) {
        return;
    }


    // REMEMBER PREVIOUS SELECTIONS

    QList<int> selectedBanks;

    for (QCheckBox *checkbox : bankResetCheckboxes) {

        if (checkbox->isChecked()) {

            selectedBanks.append(
                checkbox->property("bankNumber").toInt()
                );
        }
    }


    // REMOVE OLD CHECKBOXES

    while (QLayoutItem *item = bankLayout->takeAt(0)) {

        if (QWidget *widget = item->widget()) {
            widget->deleteLater();
        }

        delete item;
    }


    bankResetCheckboxes.clear();


    // CREATE CHECKBOXES FOR AVAILABLE BANKS

    for (int i = 0; i < availableBankNames.size(); i++) {

        int bankNumber = i + 1;

        QCheckBox *checkbox =
            new QCheckBox(
                availableBankNames.at(i),
                individualGroup
                );


        checkbox->setProperty(
            "bankNumber",
            bankNumber
            );


        checkbox->setChecked(
            selectedBanks.contains(bankNumber)
            );


        // BANK SELECTION CHANGED

        connect(checkbox,
                &QCheckBox::toggled,
                this,
                [this]()
                {
                    emit multifunctionalConfigurationChanged();
                });


        // GRID POSITION

        int row = i / 3;
        int column = i % 3;

        bankLayout->addWidget(
            checkbox,
            row,
            column
            );


        bankResetCheckboxes.append(checkbox);
    }


    updateBankResetSelection();
}


// ============================================================
// CONFIGURATION RETRIEVAL
// ============================================================

ButtonWidget::ButtonConfiguration
ButtonWidget::getButtonConfiguration(int buttonNumber) const
{
    ButtonConfiguration config;


    QLineEdit *nameEdit =
        findChild<QLineEdit*>(
            QString("lineEditButtonName%1").arg(buttonNumber)
            );

    QComboBox *functionCombo =
        findChild<QComboBox*>(
            QString("comboFunction%1").arg(buttonNumber)
            );

    QComboBox *modeCombo =
        findChild<QComboBox*>(
            QString("comboMode%1").arg(buttonNumber)
            );

    QComboBox *bankCombo =
        findChild<QComboBox*>(
            QString("comboTargetBank%1").arg(buttonNumber)
            );

    QSpinBox *midiNoteSpin =
        findChild<QSpinBox*>(
            QString("spinMidiNote%1").arg(buttonNumber)
            );

    QCheckBox *activeCheckbox =
        findChild<QCheckBox*>(
            QString("checkButton%1").arg(buttonNumber)
            );


    if (!nameEdit || !functionCombo || !modeCombo ||
        !bankCombo || !midiNoteSpin || !activeCheckbox) {

        return config;
    }


    // NAME

    config.name = nameEdit->text().trimmed();


    // ACTIVE

    config.active = activeCheckbox->isChecked();


    // MIDI NOTE

    config.midiNote = midiNoteSpin->value();


    // FUNCTION

    if (functionCombo->currentIndex() == 1) {

        config.function = ButtonFunction::BankChange;

    } else {

        config.function = ButtonFunction::MidiButton;
    }


    // MODE

    if (modeCombo->currentIndex() == 1) {

        config.mode = ButtonMode::OnOff;

    } else {

        config.mode = ButtonMode::Momentary;
    }


    // TARGET BANK

    config.targetBank = bankCombo->currentData().isValid()
                            ? bankCombo->currentData().toInt()
                            : bankCombo->currentIndex() + 1;


    return config;
}


// MULTIFUNCTIONAL CONFIGURATION

ButtonWidget::ButtonConfiguration
ButtonWidget::getMultifunctionalConfiguration() const
{
    ButtonConfiguration config;


    // NAME

    config.name =
        ui->lineEditButtonNameMulti->text().trimmed();


    // ACTIVE

    config.active =
        ui->checkMultifunctional->isChecked();


    // MIDI NOTE

    config.midiNote =
        ui->spinMidiNoteMulti->value();


    // FUNCTION

    if (ui->comboFunctionMulti->currentIndex() == 1) {

        config.function = ButtonFunction::BankReset;

    } else {

        config.function = ButtonFunction::MidiButton;
    }


    // MODE

    if (ui->comboModeMulti->currentIndex() == 1) {

        config.mode = ButtonMode::OnOff;

    } else {

        config.mode = ButtonMode::Momentary;
    }


    // BANK RESET: CURRENT BANK

    config.resetCurrentBank =
        checkResetCurrentBank->isChecked();


    // BANK RESET: ALL BANKS

    config.resetAllBanks =
        checkResetAllBanks->isChecked();


    // BANK RESET: INDIVIDUAL BANKS

    for (QCheckBox *checkbox : bankResetCheckboxes) {

        if (checkbox->isChecked()) {

            config.resetBanks.append(
                checkbox->property("bankNumber").toInt()
                );
        }
    }


    return config;
}


// ============================================================
// PUBLIC CONFIGURATION GETTERS
// ============================================================

ButtonWidget::ButtonConfiguration
ButtonWidget::buttonConfiguration(int buttonNumber) const
{
    if (buttonNumber < 1 || buttonNumber > 8) {
        return ButtonConfiguration();
    }


    return getButtonConfiguration(buttonNumber);
}


ButtonWidget::ButtonConfiguration
ButtonWidget::multifunctionalButtonConfiguration() const
{
    return getMultifunctionalConfiguration();
}


// ============================================================
// ACTIVE BUTTON GETTERS
// ============================================================

bool ButtonWidget::isButtonActive(int buttonNumber) const
{
    if (buttonNumber < 1 || buttonNumber > 8) {
        return false;
    }


    QCheckBox *checkbox =
        findChild<QCheckBox*>(
            QString("checkButton%1").arg(buttonNumber)
            );


    return checkbox && checkbox->isChecked();
}


bool ButtonWidget::isMultifunctionalActive() const
{
    return ui->checkMultifunctional->isChecked();
}


QList<int> ButtonWidget::activeButtons() const
{
    QList<int> buttons;


    for (int i = 1; i <= 8; i++) {

        if (isButtonActive(i)) {
            buttons.append(i);
        }
    }


    return buttons;
}


// ============================================================
// AVAILABLE BANKS
// ============================================================

void ButtonWidget::setAvailableBanks(const QStringList &bankNames)
{
    // STORE AVAILABLE BANK NAMES

    availableBankNames = bankNames;


    // UPDATE REGULAR BUTTON BANK COMBOBOXES

    for (int i = 1; i <= 8; i++) {

        QComboBox *bankCombo =
            findChild<QComboBox*>(
                QString("comboTargetBank%1").arg(i)
                );


        if (!bankCombo) {
            continue;
        }


        int previousBank =
            bankCombo->currentData().isValid()
                ? bankCombo->currentData().toInt()
                : bankCombo->currentIndex() + 1;


        QSignalBlocker blocker(bankCombo);


        bankCombo->clear();


        for (int j = 0; j < bankNames.size() && j < 8; j++) {

            bankCombo->addItem(
                bankNames.at(j),
                j + 1
                );
        }


        if (bankCombo->count() == 0) {
            continue;
        }


        int newIndex = qBound(
            0,
            previousBank - 1,
            bankCombo->count() - 1
            );


        bankCombo->setCurrentIndex(newIndex);
    }


    // UPDATE BANK RESET CHECKBOXES

    updateBankResetBanks();


    emit multifunctionalConfigurationChanged();
}