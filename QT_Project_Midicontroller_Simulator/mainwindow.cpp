#include "mainwindow.h"
#include "logoutput.h"
#include "monitoroutput.h"
#include "ui_mainwindow.h"
#include "command.h"

#include "configurationeditor.h"
#include "debugconfigurationviewer.h"
#include "midimonitorwidget.h"
#include "presetmanagerwidget.h"
#include "sim_controllerwidget.h"

#include "savepresetcommand.h"

#include <QSplitter>
#include <QTabWidget>
#include <QPushButton>
#include <QInputDialog>
#include <QMessageBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QStandardPaths>
#include <QTimer>
#include <QLineEdit>

namespace Gui
{
using namespace Midi;
using namespace Presets;
using namespace Simulation;

// ============================================================
// CONSTRUCTOR
// ============================================================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , idManager()
    , simController(idManager)
    , presetManager(simController.getConfiguration(), idManager)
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
    // DIGITAL CLONE GUI
    // ========================================================

    simControllerWidget = new Sim_ControllerWidget(
        simController,
        idManager,
        ui->frameSimulation
        );

    // Add simulator below the Hardware Simulation label.

    // The simulator takes all remaining height.

    ui->simulationLayout->addWidget(
        simControllerWidget,
        1
        );


    // ========================================================
    // CONFIGURATION EDITOR
    // ========================================================

    configurationEditor = new ConfigurationEditor(
        simController.getConfiguration(),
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
        simController.getConfiguration(),
        ui->midimonitor
        );


    // ========================================================
    // MIDI MONITOR AND DEBUG TABS
    // ========================================================

    midiMonitorWidget = new MidiMonitorWidget(ui->midimonitor);

    QTabWidget *monitorTabs = new QTabWidget(ui->midimonitor);

    monitorTabs->addTab(midiMonitorWidget, "Monitor");
    monitorTabs->addTab(debugConfigurationViewer, "Debug");

    ui->midiMonitorLayout->addWidget(monitorTabs);

    // Vereiste 52: useful usage of signals/slots
    // De simulator, de MidiSender en de monitor kennen elkaar niet, enkel MainWindow verbindt ze.
    // Het signaal messageSent komt uit een andere thread. Qt merkt dat en voert addMessage() veilig uit in de thread van het scherm.
    // Simulator -> queue and worker thread -> monitor

    connect(
        simControllerWidget,
        &Sim_ControllerWidget::midiMessageCreated,
        &midiSender,
        &MidiSender::send
        );

    auto monitorOutput = std::make_unique<MonitorOutput>();
    auto logOutput = std::make_unique<LogOutput>();

    connect(
        monitorOutput.get(),
        &MonitorOutput::messageSent,
        midiMonitorWidget,
        &MidiMonitorWidget::addMessage
        );

    // Button to save all messages in a file

    QPushButton *saveLogButton = new QPushButton("Save Log", monitorTabs);

    saveLogButton->setObjectName("btnSaveLog");

    monitorTabs->setCornerWidget(saveLogButton);

    connect(
        saveLogButton,
        &QPushButton::clicked,
        this,
        [this, log = logOutput.get()]()
        {
            saveLog(*log);
        }
        );

    // The sender owns the outputs from here on.

    midiSender.addOutput(std::move(monitorOutput));
    midiSender.addOutput(std::move(logOutput));


    // ========================================================
    // CONNECT MAINWINDOW DEBUG SIGNALS
    // ========================================================

    connect(
        this,
        &MainWindow::presetSavedStatusChanged,
        debugConfigurationViewer,
        &DebugConfigurationViewer::setPresetSavedStatus
        );

    connect(
        this,
        &MainWindow::jsonCreatedStatusChanged,
        debugConfigurationViewer,
        &DebugConfigurationViewer::setJsonCreatedStatus
        );


    // ========================================================
    // PRESET MANAGER WIDGET
    // ========================================================

    presetManagerWidget = new PresetManagerWidget(
        presetManager,

        // Upload handler.
        [this](const QJsonObject& json)
        {
            // Notes that are still playing must stop before the buttons are replaced.
            simControllerWidget->stopNotes();

            // Load preset into the central controller.
            simPresetReceiver.receivePreset(json);

            // Refresh configuration editor.
            configurationEditor->refreshFromConfiguration();

            // Refresh hardware simulation.
            simControllerWidget->refreshFromController();
        },

        ui->presetwindow
        );

    ui->presetLayout->addWidget(
        presetManagerWidget
        );


    // ========================================================
    // CONNECT PRESET MANAGER DEBUG SIGNALS
    // ========================================================

    connect(
        presetManagerWidget,
        &PresetManagerWidget::presetRenamed,
        debugConfigurationViewer,
        &DebugConfigurationViewer::setPresetRenamedStatus
        );

    connect(
        presetManagerWidget,
        &PresetManagerWidget::presetDeleted,
        debugConfigurationViewer,
        &DebugConfigurationViewer::setPresetDeletedStatus
        );

    connect(
        presetManagerWidget,
        &PresetManagerWidget::presetReceived,
        debugConfigurationViewer,
        &DebugConfigurationViewer::setPresetReceivedStatus
        );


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


    // ========================================================
    // DAMAGED PRESETS
    // ========================================================

    // Shown after the window has opened.

    if (!presetManager.getLoadErrors().isEmpty())
    {
        QTimer::singleShot(0, this, [this]()
        {
            QMessageBox::warning(
                this,
                "Damaged presets",
                "These presets could not be loaded:\n\n" +
                    presetManager.getLoadErrors().join("\n")
                );
        });
    }
}


// ============================================================
// SAVE LOG
// ============================================================

void MainWindow::saveLog(const LogOutput& log)
{
    const QString directory = QStandardPaths::writableLocation(
        QStandardPaths::DownloadLocation
        );

    const QString filePath = QFileDialog::getSaveFileName(
        this,
        "Save MIDI log",
        directory + "/midi-log.txt",
        "Text files (*.txt)"
        );

    if (filePath.isEmpty())
        return;

    if (!log.saveToFile(filePath))
    {
        QMessageBox::critical(
            this,
            "Save failed",
            "Could not save the MIDI log."
            );
    }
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


    // ========================================================
    // GENERATE EXPECTED PRESET ID
    // ========================================================

    uint16_t newPresetID = presetManager.getNextFreeID();


    // ========================================================
    // EXECUTE SAVE PRESET COMMAND
    // ========================================================

    SavePresetCommand command(
        presetManager,
        presetName.trimmed()
        );


    bool success = presetManagerWidget->runCommand(
        command,
        "Save failed",
        "Could not save the preset."
        );

    if (!success)
    {
        emit presetSavedStatusChanged(false);
        emit jsonCreatedStatusChanged(false);

        return;
    }


    // ========================================================
    // CHECK JSON FILE CREATION
    // ========================================================

    bool jsonCreated = false;

    auto presetInfo = presetManager.getPresetInfo(newPresetID);

    if (presetInfo.has_value())
    {
        QFileInfo fileInfo(presetInfo->filePath);

        jsonCreated =
            fileInfo.exists() &&
            fileInfo.isFile() &&
            fileInfo.size() > 0;
    }


    // ========================================================
    // UPDATE DEBUG STATUS
    // ========================================================

    emit presetSavedStatusChanged(true);

    emit jsonCreatedStatusChanged(jsonCreated);


    // ========================================================
    // REFRESH PRESET LIST
    // ========================================================

    presetManagerWidget->refreshPresets();


    // ========================================================
    // SUCCESS MESSAGE
    // ========================================================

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
} // namespace Gui
