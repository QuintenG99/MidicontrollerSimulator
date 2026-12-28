#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "idmanager.h"
#include "midisender.h"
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
class LogOutput;
class MidiMonitorWidget;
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
    // ID MANAGEMENT
    // ========================================================

    IDManager idManager;


    // ========================================================
    // DIGITAL CLONE
    // ========================================================

    Sim_Controller simController;

    Sim_ControllerWidget *simControllerWidget = nullptr;


    // ========================================================
    // PRESET MANAGEMENT
    // ========================================================

    PresetManager presetManager;

    Sim_PresetReceiver simPresetReceiver;

    PresetManagerWidget *presetManagerWidget = nullptr;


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
    // MIDI MONITOR
    // ========================================================

    MidiMonitorWidget *midiMonitorWidget = nullptr;

    // Sends the MIDI messages from its own thread
    MidiSender midiSender;


    // ========================================================
    // PRIVATE FUNCTIONS
    // ========================================================

    void savePreset();

    void saveLog(const LogOutput& log);


signals:

    // ========================================================
    // PRESET DEBUG SIGNALS
    // ========================================================

    void presetSavedStatusChanged(bool success);

    void jsonCreatedStatusChanged(bool success);

};

#endif // MAINWINDOW_H