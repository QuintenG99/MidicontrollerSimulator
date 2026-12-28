#include "configurationeditor.h"

#include "bankwidget.h"
#include "encoderwidget.h"
#include "buttonwidget.h"

#include <QComboBox>
#include <QTabWidget>
#include <QVector>
#include <QStringList>
#include <QColor>
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QSignalBlocker>

#include <array>
#include <optional>

namespace Gui
{
using namespace Configuration;

// ============================================================
// CONSTRUCTOR
// ============================================================

ConfigurationEditor::ConfigurationEditor(
    Config &config,
    QComboBox *bankCountCombo,
    QTabWidget *bankTabs,
    QVBoxLayout *encoderLayout,
    QVBoxLayout *buttonLayout,
    QLabel *encoderLabel,
    QLabel *buttonLabel,
    QObject *parent
    )
    : QObject(parent)
    , config(config)
    , bankCountCombo(bankCountCombo)
    , bankTabs(bankTabs)
    , encoderLabel(encoderLabel)
    , buttonLabel(buttonLabel)
{
    setupBankConfiguration();

    encoderLabel->hide();

    encoderBankTabs = new QTabWidget();

    encoderLayout->addWidget(encoderBankTabs);

    encoderBankTabs->hide();

    // SYNCHRONIZE BANK TABS

    connect(
        bankTabs,
        &QTabWidget::currentChanged,
        this,
        [this](int index)
        {
            if (encoderBankTabs->currentIndex() != index) {
                encoderBankTabs->setCurrentIndex(index);
            }
        });

    connect(
        encoderBankTabs,
        &QTabWidget::currentChanged,
        this,
        [this](int index)
        {
            if (this->bankTabs->currentIndex() != index) {
                this->bankTabs->setCurrentIndex(index);
            }
        });

    buttonLabel->hide();

    buttonWidget = new ButtonWidget();

    buttonLayout->addWidget(buttonWidget);

    setupButtonConfiguration();

    setupBankCountSelection();
}

// ============================================================
// REFRESH CONFIGURATION EDITOR
// ============================================================

void ConfigurationEditor::refreshFromConfiguration()
{
    // Get the current bank count from the central configuration.
    int bankCount = config.getBankCount();

    // Update the bank count selection without triggering
    // the bank count selection callback.
    {
        QSignalBlocker blocker(bankCountCombo);

        bankCountCombo->setCurrentIndex(
            bankCountCombo->findData(bankCount)
            );
    }

    // Rebuild bank and encoder configuration tabs.
    createBanks(bankCount);

    // Refresh button configuration.
    // createBanks() already does this when banks exist.
    // When there are no banks, it returns before loading buttons.
    if (bankCount == 0)
    {
        loadButtonConfiguration();
    }
}

// ============================================================
// SETUP BANK CONFIGURATION
// ============================================================

void ConfigurationEditor::setupBankConfiguration()
{
    while (bankTabs->count() > 0) {

        QWidget *page = bankTabs->widget(0);

        bankTabs->removeTab(0);

        delete page;
    }

    bankTabs->hide();
}


// ============================================================
// SETUP ENCODER CONFIGURATION
// ============================================================

void ConfigurationEditor::setupEncoderConfiguration()
{
    encoderBankTabs->hide();
}


// ============================================================
// SETUP BUTTON CONFIGURATION
// ============================================================

void ConfigurationEditor::setupButtonConfiguration()
{
    connectButtonConfiguration();
}


// ============================================================
// SETUP BANK COUNT SELECTION
// ============================================================

void ConfigurationEditor::setupBankCountSelection()
{
    bankCountCombo->clear();

    bankCountCombo->addItem(
        "Select number of banks",
        0
        );

    for (int i = 1; i <= 8; i++) {

        bankCountCombo->addItem(
            QString::number(i),
            i
            );
    }

    bankCountCombo->setCurrentIndex(
        bankCountCombo->findData(config.getBankCount())
        );

    connect(
        bankCountCombo,
        qOverload<int>(&QComboBox::currentIndexChanged),
        this,
        [this](int index)
        {
            int newBankCount =
                bankCountCombo->itemData(index).toInt();

            // STORE PREVIOUS BANK COUNT

            uint8_t previousBankCount =
                config.getBankCount();

            // UPDATE CONFIG BANK COUNT

            bool success = config.setBankCount(
                static_cast<uint8_t>(newBankCount)
                );

            // RESTORE PREVIOUS SELECTION IF INVALID

            if (!success) {

                QSignalBlocker blocker(bankCountCombo);

                bankCountCombo->setCurrentIndex(
                    bankCountCombo->findData(previousBankCount)
                    );

                // EXPLAIN WHY THE BANK COUNT DID NOT CHANGE

                QMessageBox::warning(
                    bankCountCombo,
                    "Bank still in use",
                    "The number of banks cannot be lowered. "
                    "These buttons still use a bank that would be removed:\n\n"
                        + buttonsUsingRemovedBanks(newBankCount).join("\n")
                    );

                return;
            }

            // CREATE BANKS

            createBanks(newBankCount);
        });
}


// ============================================================
// BUTTONS USING REMOVED BANKS
// ============================================================

QStringList ConfigurationEditor::buttonsUsingRemovedBanks(
    int newBankCount
    ) const
{
    QStringList buttonNames;

    // REGULAR BUTTONS: BANK CHANGE

    for (int i = 1; i <= 8; i++) {

        const ButtonConfig *button =
            config.getButton(64 + i);

        if (button &&
            button->targetBank.has_value() &&
            *button->targetBank > newBankCount) {

            buttonNames.append(
                QString("Button %1 (Bank Change)").arg(i)
                );
        }
    }

    // MULTIFUNCTIONAL BUTTON: BANK RESET

    const ButtonConfig *multifunctionalButton =
        config.getButton(73);

    if (multifunctionalButton) {

        for (int i = newBankCount; i < 8; i++) {

            if (multifunctionalButton->resetBanks[i]) {

                buttonNames.append(
                    "Multifunctional button (Bank Reset)"
                    );

                break;
            }
        }
    }

    return buttonNames;
}


// ============================================================
// CREATE BANKS
// ============================================================

void ConfigurationEditor::createBanks(int bankCount)
{
    // While the banks are being rebuilt, Config is the source of truth.
    // Without this blocker, setAvailableBanks() makes the button widget
    // write its old on-screen values over a freshly loaded preset.

    QSignalBlocker blocker(buttonWidget);

    // REMOVE EXISTING BANK TABS

    while (bankTabs->count() > 0) {

        QWidget *page = bankTabs->widget(0);

        bankTabs->removeTab(0);

        delete page;
    }

    // REMOVE EXISTING ENCODER BANK TABS

    while (encoderBankTabs->count() > 0) {

        QWidget *page = encoderBankTabs->widget(0);

        encoderBankTabs->removeTab(0);

        delete page;
    }

    // NO BANK SELECTION

    if (bankCount == 0) {

        bankTabs->hide();

        encoderBankTabs->hide();

        updateAvailableBankNames();

        return;
    }

    // CREATE BANKS

    for (int i = 1; i <= bankCount; i++) {

        BankWidget *bank = new BankWidget();

        QString defaultName =
            "Bank " + QString::number(i);

        // LOAD BANK CONFIGURATION

        loadBankConfiguration(bank, i);

        // GET SAVED BANK NAME

        QString bankName = bank->bankName();

        if (bankName.isEmpty()) {
            bankName = defaultName;
        }

        // BANK CONFIGURATION TAB

        bankTabs->addTab(
            bank,
            bankName
            );

        // ENCODER CONFIGURATION TAB

        QTabWidget *encoderTabs =
            new QTabWidget();

        encoderBankTabs->addTab(
            encoderTabs,
            bankName
            );

        // CREATE ENCODERS

        setupBankEncoders(
            bank,
            encoderTabs,
            i
            );

        // CONNECT BANK CONFIGURATION

        connectBankConfiguration(
            bank,
            i
            );

        // UPDATE BANK TAB NAMES

        connect(
            bank,
            &BankWidget::bankNameChanged,
            this,
            [this, bank, encoderTabs, defaultName]
            (const QString &name)
            {
                QString tabName =
                    name.isEmpty()
                        ? defaultName
                        : name;

                int bankIndex =
                    bankTabs->indexOf(bank);

                if (bankIndex >= 0) {

                    bankTabs->setTabText(
                        bankIndex,
                        tabName
                        );
                }

                int encoderBankIndex =
                    encoderBankTabs->indexOf(encoderTabs);

                if (encoderBankIndex >= 0) {

                    encoderBankTabs->setTabText(
                        encoderBankIndex,
                        tabName
                        );
                }

                updateAvailableBankNames();
            });
    }

    // UPDATE BUTTON TARGET BANK NAMES

    updateAvailableBankNames();

    // LOAD BUTTON CONFIGURATION

    loadButtonConfiguration();

    // SHOW CONFIGURATION

    bankTabs->show();

    encoderBankTabs->show();

    bankTabs->setCurrentIndex(0);

    encoderBankTabs->setCurrentIndex(0);
}


// ============================================================
// SETUP ENCODERS FOR ONE BANK
// ============================================================

void ConfigurationEditor::setupBankEncoders(
    BankWidget *bank,
    QTabWidget *encoderTabs,
    int bankNumber
    )
{
    QVector<EncoderWidget*> encoders;

    // CREATE 8 ENCODERS

    for (int i = 1; i <= 8; i++) {

        EncoderWidget *encoder =
            new EncoderWidget(encoderTabs);

        // HIDE ENCODERS UNTIL THEY ARE ADDED AS A TAB

        encoder->hide();

        encoders.append(encoder);

        // LOAD ENCODER CONFIGURATION

        loadEncoderConfiguration(
            encoder,
            bankNumber,
            i
            );

        // CONNECT ENCODER CONFIGURATION

        connectEncoderConfiguration(
            encoder,
            bankNumber,
            i
            );

        // UPDATE ENCODER TAB NAME

        QString defaultName =
            "Encoder " + QString::number(i);

        connect(
            encoder,
            &EncoderWidget::encoderNameChanged,
            this,
            [encoderTabs, encoder, defaultName](const QString &name)
            {
                int tabIndex =
                    encoderTabs->indexOf(encoder);

                if (tabIndex >= 0) {

                    QString tabName =
                        name.isEmpty()
                            ? defaultName
                            : name;

                    encoderTabs->setTabText(
                        tabIndex,
                        tabName
                        );
                }
            });
    }

    // UPDATE VISIBLE ENCODERS

    auto updateEncoderTabs =
        [encoderTabs, encoders](const QList<int> &activeEncoders)
    {
        while (encoderTabs->count() > 0) {

            encoderTabs->removeTab(0);
        }

        for (int encoderNumber : activeEncoders) {

            if (encoderNumber < 1 ||
                encoderNumber > encoders.size()) {

                continue;
            }

            EncoderWidget *encoder =
                encoders.at(encoderNumber - 1);

            QString tabName =
                encoder->encoderName().isEmpty()
                    ? "Encoder " + QString::number(encoderNumber)
                    : encoder->encoderName();

            encoderTabs->addTab(
                encoder,
                tabName
                );
        }
    };

    connect(
        bank,
        &BankWidget::activeEncodersChanged,
        this,
        updateEncoderTabs
        );

    updateEncoderTabs(bank->activeEncoders());

    // BANK LED COLOR: INITIAL STATE

    bool bankColorEnabled =
        bank->bankLedColorEnabled();

    QColor bankColor =
        bank->bankLedColor();

    for (EncoderWidget *encoder : encoders) {

        encoder->setBankLedColor(bankColor);

        encoder->setBankLedColorEnabled(bankColorEnabled);
    }

    // BANK LED COLOR: ENABLE / DISABLE

    connect(
        bank,
        &BankWidget::bankLedColorEnabledChanged,
        this,
        [encoders, bank](bool enabled)
        {
            QColor color = bank->bankLedColor();

            for (EncoderWidget *encoder : encoders) {

                encoder->setBankLedColor(color);

                encoder->setBankLedColorEnabled(enabled);
            }
        });

    // BANK LED COLOR: COLOR CHANGED

    connect(
        bank,
        &BankWidget::bankLedColorChanged,
        this,
        [encoders](const QColor &color)
        {
            for (EncoderWidget *encoder : encoders) {

                encoder->setBankLedColor(color);
            }
        });
}


// ============================================================
// CONNECT BANK CONFIGURATION
// ============================================================

void ConfigurationEditor::connectBankConfiguration(
    BankWidget *bank,
    int bankNumber
    )
{
    connect(
        bank,
        &BankWidget::bankNameChanged,
        this,
        [this, bankNumber](const QString &name)
        {
            config.setBankName(
                bankNumber,
                name.toStdString()
                );
        });

    connect(
        bank,
        &BankWidget::activeEncodersChanged,
        this,
        [this, bankNumber](const QList<int> &activeEncoders)
        {
            for (int i = 1; i <= 8; i++) {

                bool active =
                    activeEncoders.contains(i);

                config.setEncoderActive(
                    bankNumber,
                    i,
                    active
                    );
            }
        });

    connect(
        bank,
        &BankWidget::bankLedColorEnabledChanged,
        this,
        [this, bank, bankNumber](bool enabled)
        {
            if (!enabled) {

                config.setBankLedColor(
                    bankNumber,
                    std::nullopt
                    );

                return;
            }

            QColor color = bank->bankLedColor();

            config.setBankLedColor(
                bankNumber,
                Color{
                    static_cast<uint8_t>(color.red()),
                    static_cast<uint8_t>(color.green()),
                    static_cast<uint8_t>(color.blue())
                }
                );
        });

    connect(
        bank,
        &BankWidget::bankLedColorChanged,
        this,
        [this, bank, bankNumber](const QColor &color)
        {
            if (!bank->bankLedColorEnabled()) {
                return;
            }

            config.setBankLedColor(
                bankNumber,
                Color{
                    static_cast<uint8_t>(color.red()),
                    static_cast<uint8_t>(color.green()),
                    static_cast<uint8_t>(color.blue())
                }
                );
        });
}


// ============================================================
// CONNECT ENCODER CONFIGURATION
// ============================================================

void ConfigurationEditor::connectEncoderConfiguration(
    EncoderWidget *encoder,
    int bankNumber,
    int encoderPosition
    )
{
    connect(
        encoder,
        &EncoderWidget::encoderNameChanged,
        this,
        [this, bankNumber, encoderPosition](const QString &name)
        {
            config.setEncoderName(
                bankNumber,
                encoderPosition,
                name.toStdString()
                );
        });

    // MIDI CONFIGURATION

    connect(
        encoder,
        &EncoderWidget::encoderMidiConfigurationChanged,
        this,
        [this, encoder, bankNumber, encoderPosition]()
        {
            int channel = encoder->midiChannel();

            // MIDI NOTE IS OPTIONAL

            std::optional<uint8_t> midiNote =
                encoder->midiNote();

            std::optional<uint8_t> midiChannel;

            if (channel >= 1 && channel <= 16) {

                midiChannel =
                    static_cast<uint8_t>(channel);
            }

            config.setEncoderMidiChannel(
                bankNumber,
                encoderPosition,
                midiChannel
                );

            config.setEncoderMidiNote(
                bankNumber,
                encoderPosition,
                midiNote
                );

            config.setEncoderMidiCCRange(
                bankNumber,
                encoderPosition,
                encoder->minMidiCCValue(),
                encoder->maxMidiCCValue()
                );
        });

    // LED COLOR ENABLE / DISABLE

    connect(
        encoder,
        &EncoderWidget::ledColorEnabledChanged,
        this,
        [this, encoder, bankNumber, encoderPosition](bool enabled)
        {
            if (!enabled) {

                config.setEncoderLedColor(
                    bankNumber,
                    encoderPosition,
                    std::nullopt
                    );

                return;
            }

            QColor color = encoder->ledColor();

            config.setEncoderLedColor(
                bankNumber,
                encoderPosition,
                Color{
                    static_cast<uint8_t>(color.red()),
                    static_cast<uint8_t>(color.green()),
                    static_cast<uint8_t>(color.blue())
                }
                );
        });

    // LED COLOR CHANGED

    connect(
        encoder,
        &EncoderWidget::ledColorChanged,
        this,
        [this, encoder, bankNumber, encoderPosition](const QColor &color)
        {
            if (!encoder->individualLedColorEnabled()) {
                return;
            }

            config.setEncoderLedColor(
                bankNumber,
                encoderPosition,
                Color{
                    static_cast<uint8_t>(color.red()),
                    static_cast<uint8_t>(color.green()),
                    static_cast<uint8_t>(color.blue())
                }
                );
        });

    // ENCODER BUTTON CONFIGURATION

    connect(
        encoder,
        &EncoderWidget::buttonConfigurationChanged,
        this,
        [this, encoder, bankNumber, encoderPosition]()
        {
            EncoderWidget::ButtonConfiguration button =
                encoder->buttonConfiguration();

            // BUTTON ACTIVATION

            config.setEncoderButtonActive(
                bankNumber,
                encoderPosition,
                button.active
                );

            config.setEncoderButtonName(
                bankNumber,
                encoderPosition,
                button.name.toStdString()
                );

            // MIDI NOTE IS OPTIONAL

            config.setEncoderButtonMidiNote(
                bankNumber,
                encoderPosition,
                button.midiNote
                );

            config.setEncoderButtonFunction(
                bankNumber,
                encoderPosition,
                button.function
                );

            config.setEncoderButtonMode(
                bankNumber,
                encoderPosition,
                button.mode
                );
        });
}


// ============================================================
// CONNECT BUTTON CONFIGURATION
// ============================================================

void ConfigurationEditor::connectButtonConfiguration()
{
    // REGULAR BUTTONS

    connect(
        buttonWidget,
        &ButtonWidget::buttonConfigurationChanged,
        this,
        [this](int buttonNumber)
        {
            ButtonWidget::ButtonConfiguration button =
                buttonWidget->buttonConfiguration(buttonNumber);

            int objectNumber = 64 + buttonNumber;

            config.setButtonActive(
                objectNumber,
                button.active
                );

            config.setButtonName(
                objectNumber,
                button.name.toStdString()
                );

            // MIDI NOTE IS OPTIONAL

            config.setButtonMidiChannel(
                objectNumber,
                button.midiChannel
                );

            config.setButtonMidiNote(
                objectNumber,
                button.midiNote
                );

            config.setButtonFunction(
                objectNumber,
                button.function
                );

            config.setButtonMode(
                objectNumber,
                button.mode
                );

            if (button.function == ButtonFunction::BANK_CHANGE) {

                config.setButtonTargetBank(
                    objectNumber,
                    static_cast<uint8_t>(button.targetBank)
                    );

            } else {

                config.setButtonTargetBank(
                    objectNumber,
                    std::nullopt
                    );
            }
        });

    // MULTIFUNCTIONAL BUTTON

    connect(
        buttonWidget,
        &ButtonWidget::multifunctionalConfigurationChanged,
        this,
        [this]()
        {
            ButtonWidget::ButtonConfiguration button =
                buttonWidget->multifunctionalButtonConfiguration();

            constexpr int multifunctionalButtonNumber = 73;

            config.setButtonActive(
                multifunctionalButtonNumber,
                button.active
                );

            config.setButtonName(
                multifunctionalButtonNumber,
                button.name.toStdString()
                );

            // MIDI NOTE IS OPTIONAL

            config.setButtonMidiChannel(
                multifunctionalButtonNumber,
                button.midiChannel
                );

            config.setButtonMidiNote(
                multifunctionalButtonNumber,
                button.midiNote
                );

            config.setButtonFunction(
                multifunctionalButtonNumber,
                button.function
                );

            config.setButtonMode(
                multifunctionalButtonNumber,
                button.mode
                );

            config.setButtonResetCurrentBank(
                button.resetCurrentBank
                );

            config.setButtonResetAllBanks(
                button.resetAllBanks
                );

            std::array<bool, 8> resetBanks{};

            for (int bankNumber : button.resetBanks) {

                if (bankNumber >= 1 && bankNumber <= 8) {

                    resetBanks[bankNumber - 1] = true;
                }
            }

            config.setButtonResetBanks(resetBanks);
        });
}


// ============================================================
// LOAD BANK CONFIGURATION
// ============================================================

void ConfigurationEditor::loadBankConfiguration(
    BankWidget *bank,
    int bankNumber
    )
{
    const BankConfig *bankConfig =
        config.getBank(bankNumber);

    if (!bankConfig) {
        return;
    }

    bank->setBankName(
        QString::fromStdString(bankConfig->name)
        );

    QList<int> activeEncoders;

    for (int i = 0; i < 8; i++) {

        if (bankConfig->activeEncoders[i]) {
            activeEncoders.append(i + 1);
        }
    }

    bank->setActiveEncoders(activeEncoders);

    if (bankConfig->ledColor.has_value()) {

        const Color &color =
            bankConfig->ledColor.value();

        bank->setBankLedColor(
            QColor(
                color.red,
                color.green,
                color.blue
                )
            );

        bank->setBankLedColorEnabled(true);

    } else {

        bank->setBankLedColorEnabled(false);
    }
}


// ============================================================
// LOAD ENCODER CONFIGURATION
// ============================================================

void ConfigurationEditor::loadEncoderConfiguration(
    EncoderWidget *encoder,
    int bankNumber,
    int encoderPosition
    )
{
    const EncoderConfig *encoderConfig =
        config.getEncoder(bankNumber, encoderPosition);

    if (!encoderConfig) {
        return;
    }

    // NAME

    encoder->setEncoderName(
        QString::fromStdString(encoderConfig->name)
        );

    // MIDI CHANNEL
    // Older presets can contain no channel. The screen always shows one,
    // so channel 1 is stored to keep the screen and Config equal.

    if (!encoderConfig->midiChannel.has_value()) {

        config.setEncoderMidiChannel(bankNumber, encoderPosition, 1);
    }

    encoder->setMidiChannel(
        encoderConfig->midiChannel.value_or(1)
        );

    // MIDI NOTE

    encoder->setMidiNote(
        encoderConfig->midiNote
        );

    // MIDI CC RANGE

    encoder->setMidiCCRange(
        encoderConfig->minMidiCCValue,
        encoderConfig->maxMidiCCValue
        );

    // INDIVIDUAL LED COLOR

    if (encoderConfig->ledColor.has_value()) {

        const Color &color =
            encoderConfig->ledColor.value();

        encoder->setLedColor(
            QColor(
                color.red,
                color.green,
                color.blue
                )
            );

        encoder->setIndividualLedColorEnabled(true);

    } else {

        encoder->setIndividualLedColorEnabled(false);
    }

    // ENCODER BUTTON

    const EncoderButtonConfig *button =
        config.getEncoderButton(bankNumber, encoderPosition);

    if (button) {

        EncoderWidget::ButtonConfiguration buttonConfig;

        // BUTTON ACTIVATION

        buttonConfig.active =
            button->active;

        buttonConfig.name =
            QString::fromStdString(button->name);

        buttonConfig.midiNote =
            button->midiNote;

        buttonConfig.function =
            button->function;

        buttonConfig.mode =
            button->mode;

        encoder->setButtonConfiguration(buttonConfig);
    }
}


// ============================================================
// LOAD BUTTON CONFIGURATION
// ============================================================

void ConfigurationEditor::loadButtonConfiguration()
{
    // REGULAR BUTTONS

    for (int i = 1; i <= 8; i++) {

        int objectNumber = 64 + i;

        const ButtonConfig *button =
            config.getButton(objectNumber);

        if (!button) {
            continue;
        }

        // A bank change button without a target is shown as "Bank 1".
        // Store that choice, so the screen and Config stay equal.

        if (button->function == ButtonFunction::BANK_CHANGE &&
            !button->targetBank.has_value() &&
            config.getBankCount() > 0) {

            config.setButtonTargetBank(objectNumber, 1);
        }

        ButtonWidget::ButtonConfiguration buttonConfig;

        buttonConfig.midiChannel =
            button->midiChannel;

        buttonConfig.name =
            QString::fromStdString(button->name);

        buttonConfig.midiNote =
            button->midiNote;

        buttonConfig.function =
            button->function;

        buttonConfig.mode =
            button->mode;

        buttonConfig.active =
            button->active;

        if (button->targetBank.has_value()) {
            buttonConfig.targetBank = button->targetBank.value();
        }

        buttonWidget->setButtonConfiguration(
            i,
            buttonConfig
            );
    }

    // MULTIFUNCTIONAL BUTTON

    const ButtonConfig *button =
        config.getButton(73);

    if (!button) {
        return;
    }

    ButtonWidget::ButtonConfiguration buttonConfig;

    buttonConfig.midiChannel =
        button->midiChannel;

    buttonConfig.name =
        QString::fromStdString(button->name);

    buttonConfig.midiNote =
        button->midiNote;

    buttonConfig.function =
        button->function;

    buttonConfig.mode =
        button->mode;

    buttonConfig.active =
        button->active;

    buttonConfig.resetCurrentBank =
        button->resetCurrentBank;

    buttonConfig.resetAllBanks =
        button->resetAllBanks;

    for (int i = 0; i < 8; i++) {

        if (button->resetBanks[i]) {
            buttonConfig.resetBanks.append(i + 1);
        }
    }

    buttonWidget->setMultifunctionalButtonConfiguration(
        buttonConfig
        );
}


// ============================================================
// UPDATE AVAILABLE BANK NAMES
// ============================================================

void ConfigurationEditor::updateAvailableBankNames()
{
    QStringList bankNames;

    for (int i = 0; i < bankTabs->count(); i++) {

        bankNames.append(
            bankTabs->tabText(i)
            );
    }

    buttonWidget->setAvailableBanks(bankNames);
}
} // namespace Gui
