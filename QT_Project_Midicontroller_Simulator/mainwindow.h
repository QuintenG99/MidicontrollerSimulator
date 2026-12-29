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

namespace Midi
{
class LogOutput;
}

namespace Simulation
{
class Sim_ControllerWidget;
}

// Vereiste 36: everything in one or more self-made useful namespace(s)
// Alle code zit in vijf groepen: Midi (berichten en versturen), Configuration (instellingen), Simulation (de nagebouwde controller),
// Presets (bewaren en laden) en Gui (de schermen). In de headers zie je zo meteen waar een type vandaan komt,
// zoals Simulation::Sim_Controller hieronder, en namen als Color of Config kunnen niet botsen met die van een andere library.
namespace Gui
{
class ConfigurationEditor;
class DebugConfigurationViewer;
class MidiMonitorWidget;
class PresetManagerWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:

    explicit MainWindow(QWidget *parent = nullptr);

    ~MainWindow();

private:

    // ========================================================
    // ID-BEHEER
    // ========================================================

    Configuration::IDManager idManager;

    // ========================================================
    // DIGITALE KLOON
    // ========================================================

    Simulation::Sim_Controller simController;

    Simulation::Sim_ControllerWidget *simControllerWidget = nullptr;

    // ========================================================
    // PRESETBEHEER
    // ========================================================

    Presets::PresetManager presetManager;

    Simulation::Sim_PresetReceiver simPresetReceiver;

    PresetManagerWidget *presetManagerWidget = nullptr;

    // ========================================================
    // GUI
    // ========================================================

    Ui::MainWindow *ui;

    // ========================================================
    // CONFIGURATIE-EDITOR
    // ========================================================

    ConfigurationEditor *configurationEditor = nullptr;

    // ========================================================
    // DEBUGWEERGAVE VAN DE CONFIGURATIE
    // ========================================================

    DebugConfigurationViewer *debugConfigurationViewer = nullptr;

    // ========================================================
    // MIDI-MONITOR
    // ========================================================

    MidiMonitorWidget *midiMonitorWidget = nullptr;

    // Verstuurt de MIDI-berichten vanuit een eigen thread
    Midi::MidiSender midiSender;

    // ========================================================
    // PRIVATE FUNCTIES
    // ========================================================

    void savePreset();

    void saveLog(const Midi::LogOutput& log);

signals:

    // ========================================================
    // DEBUGSIGNALEN VAN DE PRESETS
    // ========================================================

    void presetSavedStatusChanged(bool success);

    void jsonCreatedStatusChanged(bool success);

};
} // namespace Gui

#endif // MAINWINDOW_H