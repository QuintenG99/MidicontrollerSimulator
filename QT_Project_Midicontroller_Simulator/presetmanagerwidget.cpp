#include "presetmanagerwidget.h"
#include "ui_presetmanagerwidget.h"

#include "command.h"
#include "renamepresetcommand.h"
#include "deletepresetcommand.h"
#include "uploadpresetcommand.h"

#include <QInputDialog>
#include <QMessageBox>
#include <QListWidgetItem>


// ============================================================
// CONSTRUCTOR
// ============================================================

PresetManagerWidget::PresetManagerWidget(
    PresetManager& presetManager,
    std::function<bool(const QJsonObject&)> uploadHandler,
    QWidget *parent
    )
    : QWidget(parent),
    ui(new Ui::PresetManagerWidget),
    presetManager(presetManager),
    uploadHandler(uploadHandler)
{
    ui->setupUi(this);


    // ========================================================
    // CONNECT BUTTONS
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
    // UPDATE BUTTONS WHEN SELECTION CHANGES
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
// SELECTED PRESET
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
// BUTTON STATES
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
// REFRESH PRESET LIST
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

        // Store the preset ID separately from its displayed name.
        item->setData(Qt::UserRole, preset.id);

        // Show the ID as additional information.
        item->setToolTip(
            QString("Preset ID: %1").arg(preset.id)
            );

        ui->listPresets->addItem(item);
    }

    updateButtonStates();
}


// ============================================================
// RENAME PRESET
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
    // EXECUTE RENAME COMMAND
    // ========================================================

    RenamePresetCommand command(
        presetManager,
        *selectedID,
        newName.trimmed()
        );


    // Vereiste 5: useful and correct polymorphism (explain why)
    // RenamePresetCommand wordt
    // uitgevoerd via een referentie van het basistype Command.

    Command& commandReference = command;

    bool success = commandReference.execute();


    // ========================================================
    // EMIT DEBUG SIGNAL
    // ========================================================

    emit presetRenamed(success);


    if (!success)
    {
        QMessageBox::critical(
            this,
            "Rename failed",
            "Could not rename the preset."
            );

        return;
    }


    refreshPresets();
}


// ============================================================
// DELETE PRESET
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
    // EXECUTE DELETE COMMAND
    // ========================================================

    DeletePresetCommand command(
        presetManager,
        *selectedID
        );


    // Vereiste 5: useful and correct polymorphism (explain why)
    // DeletePresetCommand wordt
    // uitgevoerd via een referentie van het basistype Command.

    Command& commandReference = command;

    bool success = commandReference.execute();


    // ========================================================
    // EMIT DEBUG SIGNAL
    // ========================================================

    emit presetDeleted(success);


    if (!success)
    {
        QMessageBox::critical(
            this,
            "Delete failed",
            "Could not delete the preset."
            );

        return;
    }


    refreshPresets();
}


// ============================================================
// UPLOAD PRESET
// ============================================================

void PresetManagerWidget::uploadSelectedPreset()
{
    auto selectedID = getSelectedPresetID();

    if (!selectedID.has_value())
        return;

    if (!uploadHandler)
        return;


    // ========================================================
    // EXECUTE UPLOAD COMMAND
    // ========================================================

    UploadPresetCommand command(
        presetManager,
        *selectedID,
        uploadHandler
        );


    // Vereiste 5: useful and correct polymorphism (explain why)
    // UploadPresetCommand wordt
    // uitgevoerd via een referentie van het basistype Command.

    Command& commandReference = command;

    bool success = commandReference.execute();


    // ========================================================
    // EMIT DEBUG SIGNAL
    // ========================================================

    emit presetReceived(success);


    if (!success)
    {
        QMessageBox::critical(
            this,
            "Upload failed",
            "Could not upload the selected preset."
            );

        return;
    }


    QMessageBox::information(
        this,
        "Upload successful",
        "The preset was successfully uploaded."
        );
}