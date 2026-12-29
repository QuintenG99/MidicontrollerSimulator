#include "buttonwidget.h"
#include "ui_buttonwidget.h"

#include <optional>
#include <cstdint>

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
#include <QFormLayout>
#include <QWidget>
#include <QLayoutItem>

namespace Gui
{
using namespace Configuration;

// ============================================================
// OPTIONELE MIDI-NOOT OMZETTEN
// ============================================================

static std::optional<uint8_t> midiNoteFromSpinBox(
    const QSpinBox *spinBox)
{
    int note = spinBox->value();

    if (note == -1) {
        return std::nullopt;
    }

    return static_cast<uint8_t>(note);
}

static int midiNoteToSpinBox(
    const std::optional<uint8_t> &note)
{
    if (!note.has_value()) {
        return -1;
    }

    return static_cast<int>(*note);
}

// ============================================================
// CONSTRUCTOR
// ============================================================

ButtonWidget::ButtonWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ButtonWidget)
{
    ui->setupUi(this);

    // ========================================================
    // CONFIGURATIE VAN DE OPTIONELE MIDI-NOOT
    // ========================================================

    // -1 betekent geen MIDI-noot.
    // 0 tot en met 127 zijn geldige MIDI-noten.

    for (int i = 1; i <= 8; i++) {

        QSpinBox *midiNoteSpin =
            findChild<QSpinBox*>(
                QString("spinMidiNote%1").arg(i)
                );

        if (midiNoteSpin) {
            midiNoteSpin->setRange(-1, 127);
            midiNoteSpin->setSpecialValueText("None");
            midiNoteSpin->setValue(-1);
        }
    }

    ui->spinMidiNoteMulti->setRange(-1, 127);
    ui->spinMidiNoteMulti->setSpecialValueText("None");
    ui->spinMidiNoteMulti->setValue(-1);

    // ========================================================
    // INITIALISATIE
    // ========================================================

    setupMidiChannels();

    setupButtonSelection();

    setupButtonNames();

    setupBankResetConfiguration();

    setupButtonConnections();

    setupMultifunctionalButtonConnections();

    for (int i = 1; i <= 8; i++) {
        updateButtonState(i);
    }

    updateMultifunctionalButtonState();
}

// ============================================================
// DESTRUCTOR
// ============================================================

ButtonWidget::~ButtonWidget()
{
    delete ui;
}

// ============================================================
// MIDI-KANALEN
// ============================================================

void ButtonWidget::setupMidiChannels()
{
    for (int i = 0; i < 9; i++) {

        bool multifunctional = (i == 8);

        QFormLayout *form =
            multifunctional
                ? ui->formMultifunctional
                : findChild<QFormLayout*>(
                      QString("formButton%1").arg(i + 1)
                      );

        if (!form) {
            continue;
        }

        QSpinBox *channelSpin = new QSpinBox(this);

        channelSpin->setRange(1, 16);

        // Zet het kanaal tussen de naam en de MIDI-noot.

        form->insertRow(1, "MIDI Channel", channelSpin);

        connect(channelSpin,
                qOverload<int>(&QSpinBox::valueChanged),
                this,
                [this, i, multifunctional]()
                {
                    if (multifunctional) {
                        emit multifunctionalConfigurationChanged();
                    } else {
                        emit buttonConfigurationChanged(i + 1);
                    }
                });

        midiChannelSpins[i] = channelSpin;
    }
}

// ============================================================
// KEUZE VAN DE KNOPPEN
// ============================================================

void ButtonWidget::setupButtonSelection()
{
    while (ui->tabWidgetButtons->count() > 0) {
        ui->tabWidgetButtons->removeTab(0);
    }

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

    connect(ui->checkMultifunctional,
            &QCheckBox::toggled,
            this,
            [this](bool active)
            {
                updateMultifunctionalActiveState(active);
            });

    updateButtonTabs();
}

// ============================================================
// KNOPTABBLADEN BIJWERKEN
// ============================================================

void ButtonWidget::updateButtonTabs()
{
    QWidget *currentPage = ui->tabWidgetButtons->currentWidget();

    while (ui->tabWidgetButtons->count() > 0) {
        ui->tabWidgetButtons->removeTab(0);
    }

    QWidget *firstActivePage = nullptr;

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

        ui->tabWidgetButtons->addTab(page, tabName);

        if (!firstActivePage) {
            firstActivePage = page;
        }
    }

    if (ui->checkMultifunctional->isChecked()) {

        QWidget *page = ui->pageMultifunctional;

        QString tabName =
            ui->lineEditButtonNameMulti->text().trimmed();

        if (tabName.isEmpty()) {
            tabName = "Multifunctional";
        }

        ui->tabWidgetButtons->addTab(page, tabName);

        if (!firstActivePage) {
            firstActivePage = page;
        }
    }

    int previousIndex =
        ui->tabWidgetButtons->indexOf(currentPage);

    if (previousIndex >= 0) {

        ui->tabWidgetButtons->setCurrentIndex(previousIndex);

    } else if (firstActivePage) {

        ui->tabWidgetButtons->setCurrentWidget(firstActivePage);
    }
}

// ============================================================
// ACTIVERING VAN EEN GEWONE KNOP BIJWERKEN
// ============================================================

void ButtonWidget::updateButtonActiveState(
    int buttonNumber,
    bool active)
{
    updateButtonTabs();

    emit buttonActiveChanged(buttonNumber, active);

    emit buttonConfigurationChanged(buttonNumber);
}

// ============================================================
// ACTIVERING VAN DE MULTIFUNCTIONELE KNOP BIJWERKEN
// ============================================================

void ButtonWidget::updateMultifunctionalActiveState(bool active)
{
    updateButtonTabs();

    emit multifunctionalActiveChanged(active);

    emit multifunctionalConfigurationChanged();
}

// ============================================================
// BEHEER VAN DE KNOPNAMEN
// ============================================================

void ButtonWidget::setupButtonNames()
{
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

// ============================================================
// NAAM VAN HET TABBLAD VAN EEN GEWONE KNOP BIJWERKEN
// ============================================================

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

    int tabIndex =
        ui->tabWidgetButtons->indexOf(page);

    if (tabIndex >= 0) {
        ui->tabWidgetButtons->setTabText(tabIndex, name);
    }
}

// ============================================================
// NAAM VAN HET MULTIFUNCTIONELE TABBLAD BIJWERKEN
// ============================================================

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
        ui->tabWidgetButtons->setTabText(tabIndex, name);
    }
}

// ============================================================
// VERBINDINGEN VAN DE KNOPPEN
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

        connect(functionCombo,
                qOverload<int>(&QComboBox::currentIndexChanged),
                this,
                [this, i]()
                {
                    updateButtonState(i);

                    emit buttonConfigurationChanged(i);
                });

        connect(modeCombo,
                qOverload<int>(&QComboBox::currentIndexChanged),
                this,
                [this, i]()
                {
                    emit buttonConfigurationChanged(i);
                });

        connect(bankCombo,
                qOverload<int>(&QComboBox::currentIndexChanged),
                this,
                [this, i]()
                {
                    emit buttonConfigurationChanged(i);
                });

        connect(midiNoteSpin,
                qOverload<int>(&QSpinBox::valueChanged),
                this,
                [this, i]()
                {
                    emit buttonConfigurationChanged(i);
                });
    }
}

// ============================================================
// VERBINDINGEN VAN DE MULTIFUNCTIONELE KNOP
// ============================================================

void ButtonWidget::setupMultifunctionalButtonConnections()
{
    connect(ui->comboFunctionMulti,
            qOverload<int>(&QComboBox::currentIndexChanged),
            this,
            [this]()
            {
                updateMultifunctionalButtonState();

                emit multifunctionalConfigurationChanged();
            });

    connect(ui->comboModeMulti,
            qOverload<int>(&QComboBox::currentIndexChanged),
            this,
            [this]()
            {
                emit multifunctionalConfigurationChanged();
            });

    connect(ui->spinMidiNoteMulti,
            qOverload<int>(&QSpinBox::valueChanged),
            this,
            [this]()
            {
                emit multifunctionalConfigurationChanged();
            });
}

// ============================================================
// BEHEER VAN DE KNOPTOESTAND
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

    if (bankChange) {

        QSignalBlocker blocker(modeCombo);

        modeCombo->setCurrentIndex(0);
    }

    modeCombo->setEnabled(!bankChange);

    if (modeLabel) {
        modeLabel->setEnabled(!bankChange);
    }

    bankCombo->setEnabled(bankChange);

    if (bankLabel) {
        bankLabel->setEnabled(bankChange);
    }
}

// ============================================================
// TOESTAND VAN DE MULTIFUNCTIONELE KNOP
// ============================================================

void ButtonWidget::updateMultifunctionalButtonState()
{
    bool bankReset =
        ui->comboFunctionMulti->currentIndex() == 1;

    if (bankReset) {

        QSignalBlocker blocker(ui->comboModeMulti);

        ui->comboModeMulti->setCurrentIndex(0);
    }

    ui->comboModeMulti->setEnabled(!bankReset);

    ui->labelModeMulti->setEnabled(!bankReset);

    updateBankResetVisibility();
}

// ============================================================
// CONFIGURATIE VAN BANK RESET
// ============================================================

void ButtonWidget::setupBankResetConfiguration()
{
    QGroupBox *groupBankReset =
        new QGroupBox(
            "Bank Reset Configuration",
            ui->pageMultifunctional
            );

    groupBankReset->setObjectName("groupBankReset");

    QVBoxLayout *mainLayout =
        new QVBoxLayout(groupBankReset);

    checkResetCurrentBank =
        new QCheckBox(
            "Current Bank",
            groupBankReset
            );

    checkResetCurrentBank->setObjectName(
        "checkResetCurrentBank"
        );

    checkResetAllBanks =
        new QCheckBox(
            "All Banks",
            groupBankReset
            );

    checkResetAllBanks->setObjectName(
        "checkResetAllBanks"
        );

    mainLayout->addWidget(checkResetCurrentBank);

    mainLayout->addWidget(checkResetAllBanks);

    QGroupBox *individualGroup =
        new QGroupBox(
            "Individual Banks",
            groupBankReset
            );

    individualGroup->setObjectName(
        "groupIndividualBanks"
        );

    QGridLayout *bankLayout =
        new QGridLayout(individualGroup);

    mainLayout->addWidget(individualGroup);

    ui->layoutMultifunctional->insertWidget(
        1,
        groupBankReset
        );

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

    groupBankReset->setVisible(false);

    updateBankResetSelection();
}

// ============================================================
// ZICHTBAARHEID VAN BANK RESET BIJWERKEN
// ============================================================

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

// ============================================================
// KEUZE VAN BANK RESET BIJWERKEN
// ============================================================

void ButtonWidget::updateBankResetSelection()
{
    bool specialSelection =
        checkResetCurrentBank->isChecked() ||
        checkResetAllBanks->isChecked();

    for (QCheckBox *checkbox : bankResetCheckboxes) {

        // "Current Bank" en "All Banks" vervangen de keuze per bank.
        // Een uitgeschakeld vakje dat aangevinkt blijft, zou toch bewaard worden.

        if (specialSelection) {

            QSignalBlocker blocker(checkbox);

            checkbox->setChecked(false);
        }

        checkbox->setEnabled(!specialSelection);
    }
}

// ============================================================
// VAKJES PER BANK BIJWERKEN
// ============================================================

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

    QList<int> selectedBanks;

    for (QCheckBox *checkbox : bankResetCheckboxes) {

        if (checkbox->isChecked()) {

            selectedBanks.append(
                checkbox->property("bankNumber").toInt()
                );
        }
    }

    while (QLayoutItem *item = bankLayout->takeAt(0)) {

        if (QWidget *widget = item->widget()) {
            widget->deleteLater();
        }

        delete item;
    }

    bankResetCheckboxes.clear();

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

        connect(checkbox,
                &QCheckBox::toggled,
                this,
                [this]()
                {
                    emit multifunctionalConfigurationChanged();
                });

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
// CONFIGURATIE VAN EEN GEWONE KNOP INSTELLEN
// ============================================================

void ButtonWidget::setButtonConfiguration(
    int buttonNumber,
    const ButtonConfiguration &config)
{
    if (buttonNumber < 1 || buttonNumber > 8) {
        return;
    }

    // Voorkom dat het laden van de configuratie signalen verstuurt.

    QSignalBlocker blocker(this);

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
        return;
    }

    // NAAM

    nameEdit->setText(config.name);

    // MIDI-KANAAL

    midiChannelSpins[buttonNumber - 1]->setValue(config.midiChannel);

    // MIDI-NOOT

    midiNoteSpin->setValue(
        midiNoteToSpinBox(config.midiNote)
        );

    // FUNCTIE

    if (config.function == ButtonFunction::BANK_CHANGE) {
        functionCombo->setCurrentIndex(1);
    } else {
        functionCombo->setCurrentIndex(0);
    }

    // MODUS

    if (config.mode == ButtonMode::ON_OFF) {
        modeCombo->setCurrentIndex(1);
    } else {
        modeCombo->setCurrentIndex(0);
    }

    // DOELBANK

    int bankIndex = bankCombo->findData(config.targetBank);

    if (bankIndex >= 0) {
        bankCombo->setCurrentIndex(bankIndex);
    }

    // ACTIEF

    activeCheckbox->setChecked(config.active);

    // WEERGAVE BIJWERKEN

    updateButtonState(buttonNumber);

    updateButtonTabName(buttonNumber);

    updateButtonTabs();
}

// ============================================================
// CONFIGURATIE VAN DE MULTIFUNCTIONELE KNOP INSTELLEN
// ============================================================

void ButtonWidget::setMultifunctionalButtonConfiguration(
    const ButtonConfiguration &config)
{
    QSignalBlocker blocker(this);

    // NAAM

    ui->lineEditButtonNameMulti->setText(config.name);

    // MIDI-KANAAL

    midiChannelSpins[8]->setValue(config.midiChannel);

    // MIDI-NOOT

    ui->spinMidiNoteMulti->setValue(
        midiNoteToSpinBox(config.midiNote)
        );

    // FUNCTIE

    if (config.function == ButtonFunction::BANK_RESET) {
        ui->comboFunctionMulti->setCurrentIndex(1);
    } else {
        ui->comboFunctionMulti->setCurrentIndex(0);
    }

    // MODUS

    if (config.mode == ButtonMode::ON_OFF) {
        ui->comboModeMulti->setCurrentIndex(1);
    } else {
        ui->comboModeMulti->setCurrentIndex(0);
    }

    // ACTIEF

    ui->checkMultifunctional->setChecked(config.active);

    // HUIDIGE BANK RESETTEN

    checkResetCurrentBank->setChecked(
        config.resetCurrentBank
        );

    // ALLE BANKEN RESETTEN

    checkResetAllBanks->setChecked(
        config.resetAllBanks
        );

    // AFZONDERLIJKE BANKEN RESETTEN

    for (QCheckBox *checkbox : bankResetCheckboxes) {

        int bankNumber =
            checkbox->property("bankNumber").toInt();

        checkbox->setChecked(
            config.resetBanks.contains(bankNumber)
            );
    }

    // WEERGAVE BIJWERKEN

    updateBankResetSelection();

    updateMultifunctionalButtonState();

    updateMultifunctionalTabName();

    updateButtonTabs();
}

// ============================================================
// CONFIGURATIE OPVRAGEN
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

    config.name = nameEdit->text().trimmed();

    config.active = activeCheckbox->isChecked();

    config.midiChannel =
        static_cast<uint8_t>(midiChannelSpins[buttonNumber - 1]->value());

    config.midiNote = midiNoteFromSpinBox(midiNoteSpin);

    if (functionCombo->currentIndex() == 1) {
        config.function = ButtonFunction::BANK_CHANGE;
    } else {
        config.function = ButtonFunction::NOTE;
    }

    if (modeCombo->currentIndex() == 1) {
        config.mode = ButtonMode::ON_OFF;
    } else {
        config.mode = ButtonMode::MOMENTARY;
    }

    config.targetBank = bankCombo->currentData().isValid()
                            ? bankCombo->currentData().toInt()
                            : bankCombo->currentIndex() + 1;

    return config;
}

// ============================================================
// CONFIGURATIE VAN DE MULTIFUNCTIONELE KNOP
// ============================================================

ButtonWidget::ButtonConfiguration
ButtonWidget::getMultifunctionalConfiguration() const
{
    ButtonConfiguration config;

    config.name =
        ui->lineEditButtonNameMulti->text().trimmed();

    config.active =
        ui->checkMultifunctional->isChecked();

    config.midiChannel =
        static_cast<uint8_t>(midiChannelSpins[8]->value());

    config.midiNote =
        midiNoteFromSpinBox(ui->spinMidiNoteMulti);

    if (ui->comboFunctionMulti->currentIndex() == 1) {
        config.function = ButtonFunction::BANK_RESET;
    } else {
        config.function = ButtonFunction::NOTE;
    }

    if (ui->comboModeMulti->currentIndex() == 1) {
        config.mode = ButtonMode::ON_OFF;
    } else {
        config.mode = ButtonMode::MOMENTARY;
    }

    config.resetCurrentBank =
        checkResetCurrentBank->isChecked();

    config.resetAllBanks =
        checkResetAllBanks->isChecked();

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
// PUBLIEKE GETTERS VAN DE CONFIGURATIE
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
// GETTERS VOOR ACTIEVE KNOPPEN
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
// BESCHIKBARE BANKEN
// ============================================================

void ButtonWidget::setAvailableBanks(const QStringList &bankNames)
{
    availableBankNames = bankNames;

    // BANKKEUZELIJSTEN VAN DE GEWONE KNOPPEN BIJWERKEN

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

    // VAKJES VAN BANK RESET BIJWERKEN

    updateBankResetBanks();

    // WIJZIGINGEN IN DE CONFIGURATIE MELDEN

    for (int i = 1; i <= 8; i++) {
        emit buttonConfigurationChanged(i);
    }

    emit multifunctionalConfigurationChanged();
}
} // namespace Gui
