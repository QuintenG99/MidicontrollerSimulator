#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "config.h"
#include "idmanager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class ConfigurationEditor;
class DebugConfigurationViewer;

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

};

#endif // MAINWINDOW_H