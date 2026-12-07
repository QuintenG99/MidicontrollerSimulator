#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "configurationeditor.h"
#include "debugconfigurationviewer.h"

#include <QSplitter>


// ============================================================
// CONSTRUCTOR
// ============================================================

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , idManager()
    , config(idManager)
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

}


// ============================================================
// DESTRUCTOR
// ============================================================

MainWindow::~MainWindow()
{
    delete ui;
}