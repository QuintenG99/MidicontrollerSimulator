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
    // ATTRIBUTEN
    // ========================================================

    Ui::PresetManagerWidget *ui;

    Presets::PresetManager& presetManager;

    std::function<void(const QJsonObject&)> uploadHandler;

    // ========================================================
    // PRIVATE FUNCTIES
    // ========================================================

    std::optional<uint16_t> getSelectedPresetID() const;

    void updateButtonStates();

    // ========================================================
    // KNOPFUNCTIES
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
    // PRESETLIJST
    // ========================================================

    void refreshPresets();

    // ========================================================
    // COMMANDO'S
    // ========================================================

    // Voert het commando uit en toont een melding als het mislukt
    bool runCommand(
        Presets::Command& command,
        const QString& errorTitle,
        const QString& errorText
        );

signals:

    // ========================================================
    // DEBUGSIGNALEN VAN DE PRESETS
    // ========================================================

    void presetRenamed(bool success);

    void presetDeleted(bool success);

    void presetReceived(bool success);

};
} // namespace Gui

#endif // PRESETMANAGERWIDGET_H