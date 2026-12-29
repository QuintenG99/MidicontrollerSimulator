#include "mainwindow.h"
#include "logoutput.h"
#include "monitoroutput.h"
#include "ui_mainwindow.h"
#include "Command.h"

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
    // HOOFDLAYOUT - PANELEN MET AANPASBARE GROOTTE
    // ========================================================

    QSplitter *mainSplitter =
        new QSplitter(Qt::Horizontal, ui->centralwidget);

    mainSplitter->setChildrenCollapsible(false);
    mainSplitter->setHandleWidth(6);

    // Haal de bestaande panelen uit de oorspronkelijke layout.

    ui->mainLayout->removeWidget(ui->configwindow);
    ui->mainLayout->removeWidget(ui->frameSimulation);
    ui->mainLayout->removeWidget(ui->rightPanel);

    // Voeg de bestaande panelen toe aan de splitter.

    mainSplitter->addWidget(ui->configwindow);
    mainSplitter->addWidget(ui->frameSimulation);
    mainSplitter->addWidget(ui->rightPanel);

    // Stel de onderlinge verhoudingen in.

    mainSplitter->setStretchFactor(0, 1);
    mainSplitter->setStretchFactor(1, 5);
    mainSplitter->setStretchFactor(2, 1);

    // Stel de begingrootte van de panelen in.

    mainSplitter->setSizes({260, 760, 300});

    // Voeg de splitter toe aan de hoofdlayout.

    ui->mainLayout->addWidget(mainSplitter);

    // ========================================================
    // GUI VAN DE DIGITALE KLOON
    // ========================================================

    simControllerWidget = new Sim_ControllerWidget(
        simController,
        idManager,
        ui->frameSimulation
        );

    // Zet de simulator onder het label Hardware Simulation.

    // De simulator neemt alle overblijvende hoogte in.

    ui->simulationLayout->addWidget(
        simControllerWidget,
        1
        );

    // ========================================================
    // CONFIGURATIE-EDITOR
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
    // DEBUGWEERGAVE VAN DE CONFIGURATIE
    // ========================================================

    debugConfigurationViewer = new DebugConfigurationViewer(
        simController.getConfiguration(),
        ui->midimonitor
        );

    // ========================================================
    // TABBLADEN MIDI-MONITOR EN DEBUG
    // ========================================================

    midiMonitorWidget = new MidiMonitorWidget(ui->midimonitor);

    QTabWidget *monitorTabs = new QTabWidget(ui->midimonitor);

    monitorTabs->addTab(midiMonitorWidget, "Monitor");
    monitorTabs->addTab(debugConfigurationViewer, "Debug");

    ui->midiMonitorLayout->addWidget(monitorTabs);

    // Vereiste 52: useful usage of signals/slots
    // De simulator, de MidiSender en de monitor kennen elkaar niet, enkel MainWindow verbindt ze.
    // Het signaal messageSent komt uit een andere thread. Qt merkt dat en voert addMessage() veilig uit in de thread van het scherm.
    // Simulator -> wachtrij en werkthread -> monitor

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

    // Knop om alle berichten in een bestand te bewaren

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

    // Vanaf hier is de sender de eigenaar van de uitgangen.

    midiSender.addOutput(std::move(monitorOutput));
    midiSender.addOutput(std::move(logOutput));

    // ========================================================
    // DEBUGSIGNALEN VAN MAINWINDOW VERBINDEN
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
    // WIDGET VAN HET PRESETBEHEER
    // ========================================================

    presetManagerWidget = new PresetManagerWidget(
        presetManager,

        // Uploadfunctie.
        [this](const QJsonObject& json)
        {
            // Noten die nog spelen, moeten stoppen voordat de knoppen vervangen worden.
            simControllerWidget->stopNotes();

            // Laad de preset in de centrale controller.
            simPresetReceiver.receivePreset(json);

            // Ververs de configuratie-editor.
            configurationEditor->refreshFromConfiguration();

            // Ververs de hardwaresimulatie.
            simControllerWidget->refreshFromController();
        },

        ui->presetwindow
        );

    ui->presetLayout->addWidget(
        presetManagerWidget
        );

    // ========================================================
    // DEBUGSIGNALEN VAN HET PRESETBEHEER VERBINDEN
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
    // KNOP OM EEN PRESET OP TE SLAAN
    // ========================================================

    QPushButton *savePresetButton =
        new QPushButton("Save Preset", ui->configwindow);

    savePresetButton->setObjectName("btnSavePreset");

    ui->configLayout->addWidget(savePresetButton);

    // Laat de configuratie meegroeien met het venster.

    ui->configLayout->setStretch(1, 1);

    connect(
        savePresetButton,
        &QPushButton::clicked,
        this,
        &MainWindow::savePreset
        );

    // ========================================================
    // BESCHADIGDE PRESETS
    // ========================================================

    // Wordt getoond nadat het venster geopend is.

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
// LOGBOEK OPSLAAN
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
// PRESET OPSLAAN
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
    // VERWACHT PRESET-ID BEPALEN
    // ========================================================

    uint16_t newPresetID = presetManager.getNextFreeID();

    // ========================================================
    // COMMANDO OPSLAAN UITVOEREN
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
    // CONTROLEER OF HET JSON-BESTAND GEMAAKT IS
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
    // DEBUGSTATUS BIJWERKEN
    // ========================================================

    emit presetSavedStatusChanged(true);

    emit jsonCreatedStatusChanged(jsonCreated);

    // ========================================================
    // PRESETLIJST VERVERSEN
    // ========================================================

    presetManagerWidget->refreshPresets();

    // ========================================================
    // MELDING DAT HET GELUKT IS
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
