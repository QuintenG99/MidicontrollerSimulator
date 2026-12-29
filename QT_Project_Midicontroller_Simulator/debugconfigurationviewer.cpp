#include "debugconfigurationviewer.h"
#include "ui_debugconfigurationviewer.h"

#include <QTreeWidgetItem>
#include <QString>
#include <QAbstractItemView>
#include <QApplication>
#include <QClipboard>
#include <QKeyEvent>
#include <QEvent>
#include <QHash>

#include <functional>

namespace Gui
{
using namespace Configuration;

// ============================================================
// HULPFUNCTIES
// ============================================================

namespace
{

QString optionalValue(const std::optional<uint8_t>& value)
{
    if (!value.has_value())
        return "None";

    return QString::number(*value);
}

QString colorToString(const std::optional<Color>& color)
{
    if (!color.has_value())
        return "None";

    return QString("RGB(%1, %2, %3)")
        .arg(color->red)
        .arg(color->green)
        .arg(color->blue);
}

QString buttonFunctionToString(ButtonFunction function)
{
    switch (function)
    {
    case ButtonFunction::NOTE:
        return "NOTE";

    case ButtonFunction::ENCODER_RESET:
        return "ENCODER_RESET";

    case ButtonFunction::BANK_RESET:
        return "BANK_RESET";

    case ButtonFunction::BANK_CHANGE:
        return "BANK_CHANGE";
    }

    return "UNKNOWN";
}

QString buttonModeToString(ButtonMode mode)
{
    switch (mode)
    {
    case ButtonMode::MOMENTARY:
        return "MOMENTARY";

    case ButtonMode::ON_OFF:
        return "ON_OFF";
    }

    return "UNKNOWN";
}

QString boolToString(bool value)
{
    return value ? "Yes" : "No";
}

QString idToString(uint16_t id)
{
    return QString("%1 (0x%2)")
    .arg(id)
        .arg(id, 4, 16, QChar('0'))
        .toUpper();
}

void addProperty(QTreeWidgetItem *parent,
                 const QString& property,
                 const QString& value)
{
    QTreeWidgetItem *item = new QTreeWidgetItem(parent);

    item->setText(0, property);
    item->setText(1, value);
}

}

// ============================================================
// CONSTRUCTOR
// ============================================================

DebugConfigurationViewer::DebugConfigurationViewer(
    Config& config,
    QWidget *parent
    )
    : QWidget(parent)
    , config(config)
    , ui(new Ui::DebugConfigurationViewer)
{
    ui->setupUi(this);

    setupTree();

    setupPresetTree();

    // ========================================================
    // CONFIGURATIE AUTOMATISCH VERVERSEN
    // ========================================================

    refreshTimer = new QTimer(this);

    connect(refreshTimer,
            &QTimer::timeout,
            this,
            &DebugConfigurationViewer::refreshConfiguration);

    refreshTimer->start(500);

    // Eerste weergave van de configuratie.

    refreshConfiguration();
}

// ============================================================
// DESTRUCTOR
// ============================================================

DebugConfigurationViewer::~DebugConfigurationViewer()
{
    delete ui;
}

// ============================================================
// BOOM OPBOUWEN
// ============================================================

void DebugConfigurationViewer::setupTree()
{
    ui->treeConfiguration->setColumnCount(2);

    ui->treeConfiguration->setHeaderLabels(
        {"Property", "Value"}
        );

    ui->treeConfiguration->setAlternatingRowColors(true);

    ui->treeConfiguration->setRootIsDecorated(true);

    ui->treeConfiguration->setUniformRowHeights(true);

    ui->treeConfiguration->setColumnWidth(0, 180);

    // ========================================================
    // KEUZE
    // ========================================================

    ui->treeConfiguration->setSelectionMode(
        QAbstractItemView::ExtendedSelection
        );

    ui->treeConfiguration->setSelectionBehavior(
        QAbstractItemView::SelectRows
        );

    // ========================================================
    // TOETSENBORD
    // ========================================================

    ui->treeConfiguration->installEventFilter(this);

    ui->treeConfiguration->setFocusPolicy(Qt::StrongFocus);
}

// ============================================================
// EVENT FILTER
// ============================================================

bool DebugConfigurationViewer::eventFilter(
    QObject *watched,
    QEvent *event
    )
{
    if (watched == ui->treeConfiguration &&
        event->type() == QEvent::KeyPress)
    {
        QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);

        // ====================================================
        // CTRL + C : GESELECTEERDE ITEMS KOPIËREN
        // ====================================================

        if (keyEvent->matches(QKeySequence::Copy))
        {
            copySelectedItems();
            return true;
        }

        // ====================================================
        // ESC : SELECTIE WISSEN
        // ====================================================

        if (keyEvent->key() == Qt::Key_Escape)
        {
            ui->treeConfiguration->clearSelection();
            return true;
        }
    }

    return QWidget::eventFilter(watched, event);
}

// ============================================================
// GESELECTEERDE ITEMS KOPIËREN
// ============================================================

void DebugConfigurationViewer::copySelectedItems()
{
    QList<QTreeWidgetItem*> selectedItems =
        ui->treeConfiguration->selectedItems();

    if (selectedItems.isEmpty())
        return;

    QString copiedText;

    for (QTreeWidgetItem *item : selectedItems)
    {
        copiedText += item->text(0);

        if (!item->text(1).isEmpty())
        {
            copiedText += "\t";
            copiedText += item->text(1);
        }

        copiedText += "\n";
    }

    QApplication::clipboard()->setText(copiedText);
}

// ============================================================
// CONFIGURATIE VERVERSEN
// ============================================================

void DebugConfigurationViewer::refreshConfiguration()
{
    QTreeWidget *tree = ui->treeConfiguration;

    // ========================================================
    // NIET VERVERSEN ZOLANG ER ITEMS GESELECTEERD ZIJN
    // ========================================================

    if (!tree->selectedItems().isEmpty())
        return;

    // ========================================================
    // ONTHOUDEN WELKE ONDERDELEN OPENGEKLAPT ZIJN
    // ========================================================

    QHash<QString, bool> expandedStates;

    bool previousTreeExists =
        tree->topLevelItemCount() > 0;

    if (previousTreeExists)
    {
        std::function<void(QTreeWidgetItem*, const QString&)> saveStates;

        saveStates =
            [&saveStates, &expandedStates](
                QTreeWidgetItem *item,
                const QString& parentPath)
        {
            QString currentPath =
                parentPath.isEmpty()
                    ? item->text(0)
                    : parentPath + "/" + item->text(0);

            expandedStates.insert(
                currentPath,
                item->isExpanded()
                );

            for (int i = 0; i < item->childCount(); i++)
            {
                saveStates(
                    item->child(i),
                    currentPath
                    );
            }
        };

        for (int i = 0; i < tree->topLevelItemCount(); i++)
        {
            saveStates(
                tree->topLevelItem(i),
                ""
                );
        }
    }

    // ========================================================
    // BOOM OPNIEUW OPBOUWEN
    // ========================================================

    tree->setUpdatesEnabled(false);

    tree->clear();

    // ========================================================
    // ALGEMEEN
    // ========================================================

    displayGeneralConfiguration();

    // ========================================================
    // BANKEN
    // ========================================================

    displayBanks();

    // ========================================================
    // ALGEMENE KNOPPEN
    // ========================================================

    displayButtons();

    // ========================================================
    // OPENGEKLAPTE ONDERDELEN HERSTELLEN
    // ========================================================

    if (previousTreeExists)
    {
        std::function<void(QTreeWidgetItem*, const QString&)> restoreStates;

        restoreStates =
            [&restoreStates, &expandedStates](
                QTreeWidgetItem *item,
                const QString& parentPath)
        {
            QString currentPath =
                parentPath.isEmpty()
                    ? item->text(0)
                    : parentPath + "/" + item->text(0);

            if (expandedStates.contains(currentPath))
            {
                item->setExpanded(
                    expandedStates.value(currentPath)
                    );
            }

            for (int i = 0; i < item->childCount(); i++)
            {
                restoreStates(
                    item->child(i),
                    currentPath
                    );
            }
        };

        for (int i = 0; i < tree->topLevelItemCount(); i++)
        {
            restoreStates(
                tree->topLevelItem(i),
                ""
                );
        }
    }
    else
    {
        // Alleen voor de eerste weergave.

        tree->expandToDepth(1);
    }

    tree->setUpdatesEnabled(true);
}

// ============================================================
// ALGEMENE CONFIGURATIE
// ============================================================

void DebugConfigurationViewer::displayGeneralConfiguration()
{
    QTreeWidgetItem *generalItem =
        new QTreeWidgetItem(ui->treeConfiguration);

    generalItem->setText(0, "General");

    addProperty(
        generalItem,
        "Bank Count",
        QString::number(config.getBankCount())
        );

    addProperty(
        generalItem,
        "Maximum Banks",
        "8"
        );
}

// ============================================================
// BANKEN
// ============================================================

void DebugConfigurationViewer::displayBanks()
{
    QTreeWidgetItem *banksItem =
        new QTreeWidgetItem(ui->treeConfiguration);

    banksItem->setText(0, "Banks");

    addProperty(
        banksItem,
        "Configured Banks",
        QString::number(config.getBankCount())
        );

    for (uint8_t bankNumber = 1;
         bankNumber <= config.getBankCount();
         bankNumber++)
    {
        displayBank(bankNumber);
    }
}

// ============================================================
// BANK
// ============================================================

void DebugConfigurationViewer::displayBank(uint8_t bankNumber)
{
    const BankConfig *bank = config.getBank(bankNumber);

    if (bank == nullptr)
        return;

    QTreeWidgetItem *bankItem =
        new QTreeWidgetItem(
            ui->treeConfiguration->topLevelItem(1)
            );

    bankItem->setText(
        0,
        QString("Bank %1").arg(bankNumber)
        );

    addProperty(
        bankItem,
        "ID",
        idToString(bank->id)
        );

    addProperty(
        bankItem,
        "Name",
        QString::fromStdString(bank->name)
        );

    addProperty(
        bankItem,
        "LED Color",
        colorToString(bank->ledColor)
        );

    // ========================================================
    // ACTIEVE ENCODERS
    // ========================================================

    uint8_t activeEncoderCount = 0;

    for (bool active : bank->activeEncoders)
    {
        if (active)
            activeEncoderCount++;
    }

    addProperty(
        bankItem,
        "Active Encoders",
        QString("%1 / 8").arg(activeEncoderCount)
        );

    // ========================================================
    // ENCODERS
    // ========================================================

    QTreeWidgetItem *encodersItem =
        new QTreeWidgetItem(bankItem);

    encodersItem->setText(0, "Encoders");

    for (uint8_t position = 1; position <= 8; position++)
    {
        displayEncoder(bankNumber, position);
    }
}

// ============================================================
// ENCODER
// ============================================================

void DebugConfigurationViewer::displayEncoder(
    uint8_t bankNumber,
    uint8_t position
    )
{
    const EncoderConfig *encoder =
        config.getEncoder(bankNumber, position);

    if (encoder == nullptr)
        return;

    QTreeWidgetItem *bankItem =
        ui->treeConfiguration->topLevelItem(1)
            ->child(bankNumber);

    if (bankItem == nullptr)
        return;

    QTreeWidgetItem *encodersItem =
        bankItem->child(
            bankItem->childCount() - 1
            );

    if (encodersItem == nullptr)
        return;

    QTreeWidgetItem *encoderItem =
        new QTreeWidgetItem(encodersItem);

    encoderItem->setText(
        0,
        QString("Encoder %1").arg(position)
        );

    addProperty(
        encoderItem,
        "ID",
        idToString(encoder->id)
        );

    addProperty(
        encoderItem,
        "Active",
        boolToString(config.isEncoderActive(bankNumber, position))
        );

    addProperty(
        encoderItem,
        "Name",
        QString::fromStdString(encoder->name)
        );

    addProperty(
        encoderItem,
        "MIDI Channel",
        optionalValue(encoder->midiChannel)
        );

    addProperty(
        encoderItem,
        "CC Number",
        optionalValue(encoder->midiNote)
        );

    addProperty(
        encoderItem,
        "CC Minimum",
        QString::number(encoder->minMidiCCValue)
        );

    addProperty(
        encoderItem,
        "CC Maximum",
        QString::number(encoder->maxMidiCCValue)
        );

    addProperty(
        encoderItem,
        "LED Color",
        colorToString(encoder->ledColor)
        );

    // ========================================================
    // ENCODERKNOP
    // ========================================================

    displayEncoderButton(bankNumber, position);
}

// ============================================================
// ENCODERKNOP
// ============================================================

void DebugConfigurationViewer::displayEncoderButton(
    uint8_t bankNumber,
    uint8_t position
    )
{
    const EncoderButtonConfig *button =
        config.getEncoderButton(bankNumber, position);

    if (button == nullptr)
        return;

    QTreeWidgetItem *bankItem =
        ui->treeConfiguration->topLevelItem(1)
            ->child(bankNumber);

    if (bankItem == nullptr)
        return;

    QTreeWidgetItem *encodersItem =
        bankItem->child(
            bankItem->childCount() - 1
            );

    if (encodersItem == nullptr)
        return;

    QTreeWidgetItem *encoderItem =
        encodersItem->child(position - 1);

    if (encoderItem == nullptr)
        return;

    QTreeWidgetItem *buttonItem =
        new QTreeWidgetItem(encoderItem);

    buttonItem->setText(0, "Encoder Button");

    addProperty(
        buttonItem,
        "ID",
        idToString(button->id)
        );

    addProperty(
        buttonItem,
        "Name",
        QString::fromStdString(button->name)
        );

    addProperty(
        buttonItem,
        "MIDI Note",
        optionalValue(button->midiNote)
        );

    addProperty(
        buttonItem,
        "Function",
        buttonFunctionToString(button->function)
        );

    addProperty(
        buttonItem,
        "Mode",
        buttonModeToString(button->mode)
        );
}

// ============================================================
// ALGEMENE KNOPPEN
// ============================================================

void DebugConfigurationViewer::displayButtons()
{
    QTreeWidgetItem *buttonsItem =
        new QTreeWidgetItem(ui->treeConfiguration);

    buttonsItem->setText(0, "General Buttons");

    for (uint8_t buttonNumber = 65;
         buttonNumber <= 73;
         buttonNumber++)
    {
        displayButton(buttonNumber);
    }
}

// ============================================================
// KNOP
// ============================================================

void DebugConfigurationViewer::displayButton(uint8_t buttonNumber)
{
    const ButtonConfig *button =
        config.getButton(buttonNumber);

    if (button == nullptr)
        return;

    QTreeWidgetItem *buttonsItem =
        ui->treeConfiguration->topLevelItem(2);

    if (buttonsItem == nullptr)
        return;

    QTreeWidgetItem *buttonItem =
        new QTreeWidgetItem(buttonsItem);

    buttonItem->setText(
        0,
        QString("Button %1").arg(buttonNumber)
        );

    addProperty(
        buttonItem,
        "ID",
        idToString(button->id)
        );

    addProperty(
        buttonItem,
        "Active",
        boolToString(button->active)
        );

    addProperty(
        buttonItem,
        "MIDI Channel",
        QString::number(button->midiChannel)
        );

    addProperty(
        buttonItem,
        "Name",
        QString::fromStdString(button->name)
        );

    addProperty(
        buttonItem,
        "MIDI Note",
        optionalValue(button->midiNote)
        );

    addProperty(
        buttonItem,
        "Function",
        buttonFunctionToString(button->function)
        );

    addProperty(
        buttonItem,
        "Mode",
        buttonModeToString(button->mode)
        );

    // ========================================================
    // DOELBANK
    // ========================================================

    addProperty(
        buttonItem,
        "Target Bank",
        optionalValue(button->targetBank)
        );

    // ========================================================
    // MULTIFUNCTIONELE KNOP
    // ========================================================

    if (buttonNumber == 73)
    {
        addProperty(
            buttonItem,
            "Reset Current Bank",
            boolToString(button->resetCurrentBank)
            );

        addProperty(
            buttonItem,
            "Reset All Banks",
            boolToString(button->resetAllBanks)
            );

        QTreeWidgetItem *resetBanksItem =
            new QTreeWidgetItem(buttonItem);

        resetBanksItem->setText(0, "Reset Selected Banks");

        for (uint8_t i = 0; i < button->resetBanks.size(); i++)
        {
            addProperty(
                resetBanksItem,
                QString("Bank %1").arg(i + 1),
                boolToString(button->resetBanks[i])
                );
        }
    }
}

// ============================================================
// DEBUG VAN HET PRESETBEHEER OPBOUWEN
// ============================================================

void DebugConfigurationViewer::setupPresetTree()
{
    QTreeWidget *tree = ui->treePresetManager;

    tree->setColumnCount(2);

    tree->setHeaderLabels({
        "Operation",
        "Result"
    });

    tree->setAlternatingRowColors(true);

    tree->setRootIsDecorated(false);

    tree->setUniformRowHeights(true);

    tree->setColumnWidth(0, 180);

    // ========================================================
    // PRESET OPGESLAGEN
    // ========================================================

    statusPresetSaved = new QTreeWidgetItem(tree);

    statusPresetSaved->setText(0, "Preset Saved");

    // ========================================================
    // JSON GEMAAKT
    // ========================================================

    statusJsonCreated = new QTreeWidgetItem(tree);

    statusJsonCreated->setText(0, "JSON Created");

    // ========================================================
    // PRESET HERNOEMD
    // ========================================================

    statusPresetRenamed = new QTreeWidgetItem(tree);

    statusPresetRenamed->setText(0, "Preset Renamed");

    // ========================================================
    // PRESET VERWIJDERD
    // ========================================================

    statusPresetDeleted = new QTreeWidgetItem(tree);

    statusPresetDeleted->setText(0, "Preset Deleted");

    // ========================================================
    // PRESET ONTVANGEN
    // ========================================================

    statusPresetReceived = new QTreeWidgetItem(tree);

    statusPresetReceived->setText(0, "Preset Received");

    // ========================================================
    // BEGINSTATUS
    // ========================================================

    setPresetSavedStatus(false);

    setJsonCreatedStatus(false);

    setPresetRenamedStatus(false);

    setPresetDeletedStatus(false);

    setPresetReceivedStatus(false);
}

// ============================================================
// PRESETSTATUS BIJWERKEN
// ============================================================

void DebugConfigurationViewer::updatePresetStatus(
    QTreeWidgetItem *item,
    bool success
    )
{
    if (item == nullptr)
        return;

    item->setText(
        1,
        success ? "TRUE" : "FALSE"
        );
}

// ============================================================
// STATUS: PRESET OPGESLAGEN
// ============================================================

void DebugConfigurationViewer::setPresetSavedStatus(bool success)
{
    updatePresetStatus(
        statusPresetSaved,
        success
        );
}

// ============================================================
// STATUS: JSON GEMAAKT
// ============================================================

void DebugConfigurationViewer::setJsonCreatedStatus(bool success)
{
    updatePresetStatus(
        statusJsonCreated,
        success
        );
}

// ============================================================
// STATUS: PRESET HERNOEMD
// ============================================================

void DebugConfigurationViewer::setPresetRenamedStatus(bool success)
{
    updatePresetStatus(
        statusPresetRenamed,
        success
        );
}

// ============================================================
// STATUS: PRESET VERWIJDERD
// ============================================================

void DebugConfigurationViewer::setPresetDeletedStatus(bool success)
{
    updatePresetStatus(
        statusPresetDeleted,
        success
        );
}

// ============================================================
// STATUS: PRESET ONTVANGEN
// ============================================================

void DebugConfigurationViewer::setPresetReceivedStatus(bool success)
{
    updatePresetStatus(
        statusPresetReceived,
        success
        );
}
} // namespace Gui
