#ifndef DEBUGCONFIGURATIONVIEWER_H
#define DEBUGCONFIGURATIONVIEWER_H

#include <QWidget>
#include <QTimer>

#include "config.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class DebugConfigurationViewer;
}
QT_END_NAMESPACE


class DebugConfigurationViewer : public QWidget
{
    Q_OBJECT

public:

    // ========================================================
    // CONSTRUCTOR / DESTRUCTOR
    // ========================================================

    explicit DebugConfigurationViewer(Config& config,
                                      QWidget *parent = nullptr);

    ~DebugConfigurationViewer();


protected:

    // ========================================================
    // KEYBOARD EVENTS
    // ========================================================

    bool eventFilter(QObject *watched, QEvent *event) override;


private slots:

    // ========================================================
    // CONFIGURATION REFRESH
    // ========================================================

    void refreshConfiguration();


private:

    // ========================================================
    // CONFIGURATION
    // ========================================================

    Config& config;


    // ========================================================
    // GUI
    // ========================================================

    Ui::DebugConfigurationViewer *ui;


    // ========================================================
    // REFRESH TIMER
    // ========================================================

    QTimer *refreshTimer = nullptr;


    // ========================================================
    // TREE CONFIGURATION
    // ========================================================

    void setupTree();

    void displayGeneralConfiguration();

    void displayBanks();

    void displayBank(uint8_t bankNumber);

    void displayEncoder(uint8_t bankNumber,
                        uint8_t position);

    void displayEncoderButton(uint8_t bankNumber,
                              uint8_t position);

    void displayButtons();

    void displayButton(uint8_t buttonNumber);


    // ========================================================
    // COPY CONFIGURATION
    // ========================================================

    void copySelectedItems();

};

#endif // DEBUGCONFIGURATIONVIEWER_H