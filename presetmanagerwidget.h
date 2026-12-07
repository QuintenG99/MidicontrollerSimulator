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

class PresetManagerWidget : public QWidget
{
    Q_OBJECT

private:

    // ========================================================
    // ATTRIBUTES
    // ========================================================

    Ui::PresetManagerWidget *ui;

    PresetManager& presetManager;

    std::function<bool(const QJsonObject&)> uploadHandler;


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
        PresetManager& presetManager,
        std::function<bool(const QJsonObject&)> uploadHandler,
        QWidget *parent = nullptr
        );

    ~PresetManagerWidget();


    // ========================================================
    // PRESET LIST
    // ========================================================

    void refreshPresets();

};

#endif // PRESETMANAGERWIDGET_H