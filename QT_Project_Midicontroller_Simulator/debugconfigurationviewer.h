#ifndef DEBUGCONFIGURATIONVIEWER_H
#define DEBUGCONFIGURATIONVIEWER_H

#include <QWidget>
#include <QTimer>

#include "config.h"

class QTreeWidgetItem;

QT_BEGIN_NAMESPACE
namespace Ui {
class DebugConfigurationViewer;
}
QT_END_NAMESPACE

namespace Gui
{
class DebugConfigurationViewer : public QWidget
{
    Q_OBJECT

public:

    explicit DebugConfigurationViewer(
        Configuration::Config& config,
        QWidget *parent = nullptr
        );

    ~DebugConfigurationViewer();

    // ========================================================
    // DEBUGSTATUS VAN HET PRESETBEHEER
    // ========================================================

    void setPresetSavedStatus(bool success);

    void setJsonCreatedStatus(bool success);

    void setPresetRenamedStatus(bool success);

    void setPresetDeletedStatus(bool success);

    void setPresetReceivedStatus(bool success);

protected:

    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:

    void refreshConfiguration();

private:

    // ========================================================
    // CONFIGURATIE
    // ========================================================

    Configuration::Config& config;

    Ui::DebugConfigurationViewer *ui;

    QTimer *refreshTimer = nullptr;

    // ========================================================
    // DEBUGWEERGAVE VAN DE CONFIGURATIE
    // ========================================================

    void setupTree();

    void displayGeneralConfiguration();

    void displayBanks();

    void displayBank(uint8_t bankNumber);

    void displayEncoder(
        uint8_t bankNumber,
        uint8_t position
        );

    void displayEncoderButton(
        uint8_t bankNumber,
        uint8_t position
        );

    void displayButtons();

    void displayButton(uint8_t buttonNumber);

    void copySelectedItems();

    // ========================================================
    // DEBUG VAN HET PRESETBEHEER
    // ========================================================

    void setupPresetTree();

    void updatePresetStatus(
        QTreeWidgetItem *item,
        bool success
        );

    QTreeWidgetItem *statusPresetSaved = nullptr;

    QTreeWidgetItem *statusJsonCreated = nullptr;

    QTreeWidgetItem *statusPresetRenamed = nullptr;

    QTreeWidgetItem *statusPresetDeleted = nullptr;

    QTreeWidgetItem *statusPresetReceived = nullptr;
};
} // namespace Gui

#endif // DEBUGCONFIGURATIONVIEWER_H