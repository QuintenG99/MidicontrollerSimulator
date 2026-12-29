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

    // BANKTABBLADEN SYNCHRONISEREN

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
// CONFIGURATIE-EDITOR VERVERSEN
// ============================================================

void ConfigurationEditor::refreshFromConfiguration()
{
    // Haal het huidige aantal banken uit de centrale configuratie.
    int bankCount = config.getBankCount();

    // Werk de keuze van het aantal banken bij zonder
    // dat de functie voor een nieuwe keuze start.
    {
        QSignalBlocker blocker(bankCountCombo);

        bankCountCombo->setCurrentIndex(
            bankCountCombo->findData(bankCount)
            );
    }

    // Bouw de tabbladen van de banken en encoders opnieuw op.
    createBanks(bankCount);

    // Ververs de knopconfiguratie.
    // createBanks() doet dit al als er banken zijn.
    // Zonder banken stopt die functie voordat de knoppen geladen worden.
    if (bankCount == 0)
    {
        loadButtonConfiguration();
    }
}

// ============================================================
// BANKCONFIGURATIE OPBOUWEN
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
// ENCODERCONFIGURATIE OPBOUWEN
// ============================================================

void ConfigurationEditor::setupEncoderConfiguration()
{
    encoderBankTabs->hide();
}

// ============================================================
// KNOPCONFIGURATIE OPBOUWEN
// ============================================================

void ConfigurationEditor::setupButtonConfiguration()
{
    connectButtonConfiguration();
}

// ============================================================
// KEUZE VAN HET AANTAL BANKEN OPBOUWEN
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

            // VORIG AANTAL BANKEN BEWAREN

            uint8_t previousBankCount =
                config.getBankCount();

            // AANTAL BANKEN IN CONFIG BIJWERKEN

            bool success = config.setBankCount(
                static_cast<uint8_t>(newBankCount)
                );

            // VORIGE KEUZE HERSTELLEN ALS DE NIEUWE ONGELDIG IS

            if (!success) {

                QSignalBlocker blocker(bankCountCombo);

                bankCountCombo->setCurrentIndex(
                    bankCountCombo->findData(previousBankCount)
                    );

                // UITLEGGEN WAAROM HET AANTAL BANKEN NIET VERANDERD IS

                QMessageBox::warning(
                    bankCountCombo,
                    "Bank still in use",
                    "The number of banks cannot be lowered. "
                    "These buttons still use a bank that would be removed:\n\n"
                        + buttonsUsingRemovedBanks(newBankCount).join("\n")
                    );

                return;
            }

            // BANKEN MAKEN

            createBanks(newBankCount);
        });
}

// ============================================================
// KNOPPEN DIE VERWIJDERDE BANKEN GEBRUIKEN
// ============================================================

QStringList ConfigurationEditor::buttonsUsingRemovedBanks(
    int newBankCount
    ) const
{
    QStringList buttonNames;

    // GEWONE KNOPPEN: BANK CHANGE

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

    // MULTIFUNCTIONELE KNOP: BANK RESET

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
// BANKEN MAKEN
// ============================================================

void ConfigurationEditor::createBanks(int bankCount)
{
    // Terwijl de banken opnieuw opgebouwd worden, is Config de juiste bron.
    // Zonder deze blocker zou de knopwidget door setAvailableBanks()
    // zijn oude waarden over een pas geladen preset schrijven.

    QSignalBlocker blocker(buttonWidget);

    // BESTAANDE BANKTABBLADEN VERWIJDEREN

    while (bankTabs->count() > 0) {

        QWidget *page = bankTabs->widget(0);

        bankTabs->removeTab(0);

        delete page;
    }

    // BESTAANDE ENCODERTABBLADEN VERWIJDEREN

    while (encoderBankTabs->count() > 0) {

        QWidget *page = encoderBankTabs->widget(0);

        encoderBankTabs->removeTab(0);

        delete page;
    }

    // GEEN BANKEN GEKOZEN

    if (bankCount == 0) {

        bankTabs->hide();

        encoderBankTabs->hide();

        updateAvailableBankNames();

        return;
    }

    // BANKEN MAKEN

    for (int i = 1; i <= bankCount; i++) {

        BankWidget *bank = new BankWidget();

        QString defaultName =
            "Bank " + QString::number(i);

        // BANKCONFIGURATIE LADEN

        loadBankConfiguration(bank, i);

        // BEWAARDE BANKNAAM OPVRAGEN

        QString bankName = bank->bankName();

        if (bankName.isEmpty()) {
            bankName = defaultName;
        }

        // TABBLAD MET DE BANKCONFIGURATIE

        bankTabs->addTab(
            bank,
            bankName
            );

        // TABBLAD MET DE ENCODERCONFIGURATIE

        QTabWidget *encoderTabs =
            new QTabWidget();

        encoderBankTabs->addTab(
            encoderTabs,
            bankName
            );

        // ENCODERS MAKEN

        setupBankEncoders(
            bank,
            encoderTabs,
            i
            );

        // BANKCONFIGURATIE VERBINDEN

        connectBankConfiguration(
            bank,
            i
            );

        // NAMEN VAN DE BANKTABBLADEN BIJWERKEN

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

    // NAMEN VAN DE DOELBANKEN BIJWERKEN

    updateAvailableBankNames();

    // KNOPCONFIGURATIE LADEN

    loadButtonConfiguration();

    // CONFIGURATIE TONEN

    bankTabs->show();

    encoderBankTabs->show();

    bankTabs->setCurrentIndex(0);

    encoderBankTabs->setCurrentIndex(0);
}

// ============================================================
// ENCODERS VAN ÉÉN BANK OPBOUWEN
// ============================================================

void ConfigurationEditor::setupBankEncoders(
    BankWidget *bank,
    QTabWidget *encoderTabs,
    int bankNumber
    )
{
    QVector<EncoderWidget*> encoders;

    // MAAK 8 ENCODERS

    for (int i = 1; i <= 8; i++) {

        EncoderWidget *encoder =
            new EncoderWidget(encoderTabs);

        // VERBERG ENCODERS TOT ZE ALS TABBLAD TOEGEVOEGD ZIJN

        encoder->hide();

        encoders.append(encoder);

        // ENCODERCONFIGURATIE LADEN

        loadEncoderConfiguration(
            encoder,
            bankNumber,
            i
            );

        // ENCODERCONFIGURATIE VERBINDEN

        connectEncoderConfiguration(
            encoder,
            bankNumber,
            i
            );

        // NAAM VAN HET ENCODERTABBLAD BIJWERKEN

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

    // ZICHTBARE ENCODERS BIJWERKEN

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

    // LEDKLEUR VAN DE BANK: BEGINTOESTAND

    bool bankColorEnabled =
        bank->bankLedColorEnabled();

    QColor bankColor =
        bank->bankLedColor();

    for (EncoderWidget *encoder : encoders) {

        encoder->setBankLedColor(bankColor);

        encoder->setBankLedColorEnabled(bankColorEnabled);
    }

    // LEDKLEUR VAN DE BANK: AAN / UIT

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

    // LEDKLEUR VAN DE BANK: KLEUR GEWIJZIGD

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
// BANKCONFIGURATIE VERBINDEN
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
// ENCODERCONFIGURATIE VERBINDEN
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

    // MIDI-CONFIGURATIE

    connect(
        encoder,
        &EncoderWidget::encoderMidiConfigurationChanged,
        this,
        [this, encoder, bankNumber, encoderPosition]()
        {
            int channel = encoder->midiChannel();

            // DE MIDI-NOOT IS OPTIONEEL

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

    // LEDKLEUR AAN / UIT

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

    // LEDKLEUR GEWIJZIGD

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

    // CONFIGURATIE VAN DE ENCODERKNOP

    connect(
        encoder,
        &EncoderWidget::buttonConfigurationChanged,
        this,
        [this, encoder, bankNumber, encoderPosition]()
        {
            EncoderWidget::ButtonConfiguration button =
                encoder->buttonConfiguration();

            // KNOP ACTIVEREN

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

            // DE MIDI-NOOT IS OPTIONEEL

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
// KNOPCONFIGURATIE VERBINDEN
// ============================================================

void ConfigurationEditor::connectButtonConfiguration()
{
    // GEWONE KNOPPEN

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

            // DE MIDI-NOOT IS OPTIONEEL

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

    // MULTIFUNCTIONELE KNOP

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

            // DE MIDI-NOOT IS OPTIONEEL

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
// BANKCONFIGURATIE LADEN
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
// ENCODERCONFIGURATIE LADEN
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

    // NAAM

    encoder->setEncoderName(
        QString::fromStdString(encoderConfig->name)
        );

    // MIDI-KANAAL
    // Oudere presets kunnen geen kanaal bevatten. Het scherm toont er altijd een,
    // dus wordt kanaal 1 bewaard om het scherm en Config gelijk te houden.

    if (!encoderConfig->midiChannel.has_value()) {

        config.setEncoderMidiChannel(bankNumber, encoderPosition, 1);
    }

    encoder->setMidiChannel(
        encoderConfig->midiChannel.value_or(1)
        );

    // MIDI-NOOT

    encoder->setMidiNote(
        encoderConfig->midiNote
        );

    // MIDI CC-BEREIK

    encoder->setMidiCCRange(
        encoderConfig->minMidiCCValue,
        encoderConfig->maxMidiCCValue
        );

    // EIGEN LEDKLEUR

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

    // ENCODERKNOP

    const EncoderButtonConfig *button =
        config.getEncoderButton(bankNumber, encoderPosition);

    if (button) {

        EncoderWidget::ButtonConfiguration buttonConfig;

        // KNOP ACTIVEREN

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
// KNOPCONFIGURATIE LADEN
// ============================================================

void ConfigurationEditor::loadButtonConfiguration()
{
    // GEWONE KNOPPEN

    for (int i = 1; i <= 8; i++) {

        int objectNumber = 64 + i;

        const ButtonConfig *button =
            config.getButton(objectNumber);

        if (!button) {
            continue;
        }

        // Een Bank Change-knop zonder doelbank wordt getoond als "Bank 1".
        // Bewaar die keuze, zodat het scherm en Config gelijk blijven.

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

    // MULTIFUNCTIONELE KNOP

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
// NAMEN VAN DE BESCHIKBARE BANKEN BIJWERKEN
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
