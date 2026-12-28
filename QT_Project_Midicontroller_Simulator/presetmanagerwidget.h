#ifndef PRESETMANAGERWIDGET_H
#define PRESETMANAGERWIDGET_H

#include <QWidget>
#include <QJsonObject>

#include <functional>
#include <cstdint>

#include "presetmanager.h"

namespace Ui {
class PresetManagerWidget;
}

namespace Presets
{
class Command;
}

namespace Gui
{
class PresetManagerWidget : public QWidget
{
    Q_OBJECT

private:

    // ========================================================
    // ATTRIBUTES
    // ========================================================

    Ui::PresetManagerWidget *ui;

    Presets::PresetManager& presetManager;

    std::function<void(const QJsonObject&)> uploadHandler;


    // ========================================================
    // PRIVATE FUNCTIONS
    // ========================================================

    std::optional<uint16_t> getSelectedPresetID() const;

    void updateButtonStates();


    // ========================================================
    // BUTTON FUNCTIONS
    // ========================================================

    void renameSelectedPreset();

    void deleteSelectedPreset();

    void uploadSelectedPreset();


public:

    // ========================================================
    // CONSTRUCTOR
    // ========================================================

    explicit PresetManagerWidget(
        Presets::PresetManager& presetManager,
        std::function<void(const QJsonObject&)> uploadHandler,
        QWidget *parent = nullptr
        );

    ~PresetManagerWidget();


    // ========================================================
    // PRESET LIST
    // ========================================================

    void refreshPresets();


    // ========================================================
    // COMMANDS
    // ========================================================

    // Executes the command and shows a message when it fails
    bool runCommand(
        Presets::Command& command,
        const QString& errorTitle,
        const QString& errorText
        );


signals:

    // ========================================================
    // PRESET DEBUG SIGNALS
    // ========================================================

    void presetRenamed(bool success);

    void presetDeleted(bool success);

    void presetReceived(bool success);

};
} // namespace Gui

#endif // PRESETMANAGERWIDGET_H