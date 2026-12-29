#include "presetmanagerwidget.h"
#include "presetexception.h"
#include "ui_presetmanagerwidget.h"

#include "Command.h"
#include "renamepresetcommand.h"
#include "deletepresetcommand.h"
#include "uploadpresetcommand.h"

#include <QInputDialog>
#include <QMessageBox>
#include <QListWidgetItem>

namespace Gui
{
using namespace Presets;

// ============================================================
// CONSTRUCTOR
// ============================================================

PresetManagerWidget::PresetManagerWidget(
    PresetManager& presetManager,
    std::function<void(const QJsonObject&)> uploadHandler,
    QWidget *parent
    )
    : QWidget(parent),
    ui(new Ui::PresetManagerWidget),
    presetManager(presetManager),
    uploadHandler(uploadHandler)
{
    ui->setupUi(this);

    // ========================================================
    // KNOPPEN VERBINDEN
    // ========================================================

    connect(
        ui->btnRenamePreset,
        &QPushButton::clicked,
        this,
        &PresetManagerWidget::renameSelectedPreset
        );

    connect(
        ui->btnDeletePreset,
        &QPushButton::clicked,
        this,
        &PresetManagerWidget::deleteSelectedPreset
        );

    connect(
        ui->btnUploadPreset,
        &QPushButton::clicked,
        this,
        &PresetManagerWidget::uploadSelectedPreset
        );

    // ========================================================
    // KNOPPEN BIJWERKEN ALS DE KEUZE VERANDERT
    // ========================================================

    connect(
        ui->listPresets,
        &QListWidget::itemSelectionChanged,
        this,
        &PresetManagerWidget::updateButtonStates
        );

    refreshPresets();

    updateButtonStates();
}

// ============================================================
// DESTRUCTOR
// ============================================================

PresetManagerWidget::~PresetManagerWidget()
{
    delete ui;
}

// ============================================================
// GEKOZEN PRESET
// ============================================================

std::optional<uint16_t>
PresetManagerWidget::getSelectedPresetID() const
{
    QListWidgetItem *item = ui->listPresets->currentItem();

    if (!item)
        return std::nullopt;

    uint id = item->data(Qt::UserRole).toUInt();

    if (id == 0 || id > 65535)
        return std::nullopt;

    return static_cast<uint16_t>(id);
}

// ============================================================
// TOESTAND VAN DE KNOPPEN
// ============================================================

void PresetManagerWidget::updateButtonStates()
{
    bool hasSelection = getSelectedPresetID().has_value();

    ui->btnRenamePreset->setEnabled(hasSelection);

    ui->btnDeletePreset->setEnabled(hasSelection);

    ui->btnUploadPreset->setEnabled(
        hasSelection && static_cast<bool>(uploadHandler)
        );
}

// ============================================================
// PRESETLIJST VERVERSEN
// ============================================================

void PresetManagerWidget::refreshPresets()
{
    ui->listPresets->clear();

    std::vector<PresetInfo> presets = presetManager.getPresets();

    // Vereiste 38: at least 4 useful const references for variables
    // Voor elke preset worden alleen de naam en het ID gelezen om de lijst te vullen.
    // Met const& wordt PresetInfo, met zijn naam en bestandspad, niet telkens gekopieerd.
    for (const PresetInfo& preset : presets)
    {
        QListWidgetItem *item =
            new QListWidgetItem(preset.name);

        // Bewaar het preset-ID apart van de getoonde naam.
        item->setData(Qt::UserRole, preset.id);

        // Toon het ID als extra informatie.
        item->setToolTip(
            QString("Preset ID: %1").arg(preset.id)
            );

        ui->listPresets->addItem(item);
    }

    updateButtonStates();
}

// ============================================================
// COMMANDO UITVOEREN
// ============================================================

// Vereiste 5: useful and correct polymorphism (explain why)
// runCommand() krijgt een Command& en weet niet of het opslaan, hernoemen, verwijderen of uploaden is. execute() voert toch
// de juiste actie uit. Zo staan het uitvoeren, de foutafhandeling en de foutmelding één keer in de code in plaats van vier keer.
bool PresetManagerWidget::runCommand(
    Command& command,
    const QString& errorTitle,
    const QString& errorText
    )
{
    // Vereiste 48: useful exception handling
    // Een beschadigde preset mag het programma niet laten stoppen. Een PresetException uit eender welk commando wordt hier opgevangen
    // en de gebruiker ziet de precieze reden. De simulator houdt zijn vorige configuratie, want die wordt pas na het lezen vervangen.
    try
    {
        if (command.execute())
            return true;

        QMessageBox::critical(this, errorTitle, errorText);
    }
    catch (const PresetException& exception)
    {
        QMessageBox::critical(
            this,
            errorTitle,
            errorText + "\n\n" + QString::fromStdString(exception.what())
            );
    }

    return false;
}

// ============================================================
// PRESET HERNOEMEN
// ============================================================

void PresetManagerWidget::renameSelectedPreset()
{
    auto selectedID = getSelectedPresetID();

    if (!selectedID.has_value())
        return;

    auto presetInfo = presetManager.getPresetInfo(*selectedID);

    if (!presetInfo.has_value())
        return;

    bool accepted = false;

    QString newName = QInputDialog::getText(
        this,
        "Rename Preset",
        "New preset name:",
        QLineEdit::Normal,
        presetInfo->name,
        &accepted
        );

    if (!accepted)
        return;

    if (newName.trimmed().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Invalid name",
            "The preset name cannot be empty."
            );

        return;
    }

    // ========================================================
    // COMMANDO HERNOEMEN UITVOEREN
    // ========================================================

    RenamePresetCommand command(
        presetManager,
        *selectedID,
        newName.trimmed()
        );

    bool success = runCommand(
        command,
        "Rename failed",
        "Could not rename the preset."
        );

    // ========================================================
    // DEBUGSIGNAAL VERSTUREN
    // ========================================================

    emit presetRenamed(success);

    if (!success)
        return;

    refreshPresets();
}

// ============================================================
// PRESET VERWIJDEREN
// ============================================================

void PresetManagerWidget::deleteSelectedPreset()
{
    auto selectedID = getSelectedPresetID();

    if (!selectedID.has_value())
        return;

    auto presetInfo = presetManager.getPresetInfo(*selectedID);

    if (!presetInfo.has_value())
        return;

    QMessageBox::StandardButton answer =
        QMessageBox::question(
            this,
            "Delete Preset",
            QString("Are you sure you want to delete '%1'?")
                .arg(presetInfo->name),
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No
            );

    if (answer != QMessageBox::Yes)
        return;

    // ========================================================
    // COMMANDO VERWIJDEREN UITVOEREN
    // ========================================================

    DeletePresetCommand command(
        presetManager,
        *selectedID
        );

    bool success = runCommand(
        command,
        "Delete failed",
        "Could not delete the preset."
        );

    // ========================================================
    // DEBUGSIGNAAL VERSTUREN
    // ========================================================

    emit presetDeleted(success);

    if (!success)
        return;

    refreshPresets();
}

// ============================================================
// PRESET UPLOADEN
// ============================================================

void PresetManagerWidget::uploadSelectedPreset()
{
    auto selectedID = getSelectedPresetID();

    if (!selectedID.has_value())
        return;

    if (!uploadHandler)
        return;

    // ========================================================
    // COMMANDO UPLOADEN UITVOEREN
    // ========================================================

    UploadPresetCommand command(
        presetManager,
        *selectedID,
        uploadHandler
        );

    bool success = runCommand(
        command,
        "Upload failed",
        "Could not upload the selected preset."
        );

    // ========================================================
    // DEBUGSIGNAAL VERSTUREN
    // ========================================================

    emit presetReceived(success);

    if (!success)
        return;

    QMessageBox::information(
        this,
        "Upload successful",
        "The preset was successfully uploaded."
        );
}
} // namespace Gui
