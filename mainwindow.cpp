#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "configurationeditor.h"
#include "debugconfigurationviewer.h"
#include "presetmanagerwidget.h"

#include "savepresetcommand.h"

#include <QSplitter>
#include <QPushButton>
#include <QInputDialog>
#include <QMessageBox>


// ============================================================
// CONSTRUCTOR
// ============================================================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , idManager()
    , config(idManager)
    , presetManager(config, idManager)
    , simController(idManager)
    , simPresetReceiver(simController, idManager)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    // ========================================================
    // MAIN LAYOUT - RESIZABLE PANELS
    // ========================================================

    QSplitter *mainSplitter =
        new QSplitter(Qt::Horizontal, ui->centralwidget);

    mainSplitter->setChildrenCollapsible(false);
    mainSplitter->setHandleWidth(6);


    // Remove existing panels from the original layout.

    ui->mainLayout->removeWidget(ui->configwindow);
    ui->mainLayout->removeWidget(ui->frameSimulation);
    ui->mainLayout->removeWidget(ui->rightPanel);


    // Add existing panels to the splitter.

    mainSplitter->addWidget(ui->configwindow);
    mainSplitter->addWidget(ui->frameSimulation);
    mainSplitter->addWidget(ui->rightPanel);


    // Set relative stretch factors.

    mainSplitter->setStretchFactor(0, 1);
    mainSplitter->setStretchFactor(1, 5);
    mainSplitter->setStretchFactor(2, 1);


    // Set initial panel sizes.

    mainSplitter->setSizes({260, 760, 300});


    // Add splitter to the main layout.

    ui->mainLayout->addWidget(mainSplitter);


    // ========================================================
    // CONFIGURATION EDITOR
    // ========================================================

    configurationEditor = new ConfigurationEditor(
        config,
        ui->comboBankCount,
        ui->tabWidgetBanks,
        ui->encoderLayout,
        ui->buttonLayout,
        ui->labelEncoder,
        ui->labelButton,
        this
        );


    // ========================================================
    // DEBUG CONFIGURATION VIEWER
    // ========================================================

    debugConfigurationViewer = new DebugConfigurationViewer(
        config,
        ui->midimonitor
        );

    ui->midiMonitorLayout->addWidget(debugConfigurationViewer);


    // ========================================================
    // PRESET MANAGER WIDGET
    // ========================================================

    presetManagerWidget = new PresetManagerWidget(
        presetManager,

        // Upload handler.
        [this](const QJsonObject& json)
        {
            return simPresetReceiver.receivePreset(json);
        },

        ui->presetwindow
        );

    ui->presetLayout->addWidget(presetManagerWidget);


    // ========================================================
    // SAVE PRESET BUTTON
    // ========================================================

    QPushButton *savePresetButton =
        new QPushButton("Save Preset", ui->configwindow);

    savePresetButton->setObjectName("btnSavePreset");

    ui->configLayout->addWidget(savePresetButton);

    // Keep the configuration toolbox expandable.
    ui->configLayout->setStretch(1, 1);

    connect(
        savePresetButton,
        &QPushButton::clicked,
        this,
        &MainWindow::savePreset
        );

}


// ============================================================
// SAVE PRESET
// ============================================================

void MainWindow::savePreset()
{
    bool accepted = false;

    QString presetName = QInputDialog::getText(
        this,
        "Save Preset",
        "Preset name:",
        QLineEdit::Normal,
        "",
        &accepted
        );

    if (!accepted)
        return;

    if (presetName.trimmed().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Invalid name",
            "The preset name cannot be empty."
            );

        return;
    }


    // Execute SavePresetCommand.

    SavePresetCommand command(
        presetManager,
        presetName.trimmed()
        );

    if (!command.execute())
    {
        QMessageBox::critical(
            this,
            "Save failed",
            "Could not save the preset."
            );

        return;
    }


    // Refresh the preset list.

    presetManagerWidget->refreshPresets();


    QMessageBox::information(
        this,
        "Preset saved",
        "The preset was successfully saved."
        );
}


// ============================================================
// DESTRUCTOR
// ============================================================

MainWindow::~MainWindow()
{
    delete ui;
}