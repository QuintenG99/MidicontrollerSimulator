#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "config.h"
#include "idmanager.h"
#include "presetmanager.h"
#include "sim_controller.h"
#include "sim_presetreceiver.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class ConfigurationEditor;
class DebugConfigurationViewer;
class PresetManagerWidget;
class Sim_ControllerWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:

    explicit MainWindow(QWidget *parent = nullptr);

    ~MainWindow();


private:

    // ========================================================
    // CONFIGURATION
    // ========================================================

    IDManager idManager;

    Config config;


    // ========================================================
    // PRESET MANAGEMENT
    // ========================================================

    PresetManager presetManager;

    PresetManagerWidget *presetManagerWidget = nullptr;


    // ========================================================
    // DIGITAL CLONE
    // ========================================================

    Sim_Controller simController;

    Sim_PresetReceiver simPresetReceiver;

    Sim_ControllerWidget *simControllerWidget = nullptr;


    // ========================================================
    // GUI
    // ========================================================

    Ui::MainWindow *ui;


    // ========================================================
    // CONFIGURATION EDITOR
    // ========================================================

    ConfigurationEditor *configurationEditor = nullptr;


    // ========================================================
    // DEBUG CONFIGURATION VIEWER
    // ========================================================

    DebugConfigurationViewer *debugConfigurationViewer = nullptr;


    // ========================================================
    // PRIVATE FUNCTIONS
    // ========================================================

    void savePreset();


signals:

    // ========================================================
    // PRESET DEBUG SIGNALS
    // ========================================================

    void presetSavedStatusChanged(bool success);

    void jsonCreatedStatusChanged(bool success);

};

#endif // MAINWINDOW_H