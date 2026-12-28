#ifndef CONFIGURATIONEDITOR_H
#define CONFIGURATIONEDITOR_H

#include <QObject>
#include <QStringList>

#include "config.h"

class QComboBox;
class QTabWidget;
class QVBoxLayout;
class QLabel;

namespace Gui
{
class BankWidget;
class EncoderWidget;
class ButtonWidget;

class ConfigurationEditor : public QObject
{
public:

    explicit ConfigurationEditor(
        Configuration::Config &config,
        QComboBox *bankCountCombo,
        QTabWidget *bankTabs,
        QVBoxLayout *encoderLayout,
        QVBoxLayout *buttonLayout,
        QLabel *encoderLabel,
        QLabel *buttonLabel,
        QObject *parent = nullptr
        );

    // Configuration synchronization
    void refreshFromConfiguration();
private:

    // ========================================================
    // CONFIGURATION
    // ========================================================

    Configuration::Config &config;


    // ========================================================
    // GUI
    // ========================================================

    QComboBox *bankCountCombo = nullptr;

    QTabWidget *bankTabs = nullptr;
    QTabWidget *encoderBankTabs = nullptr;

    ButtonWidget *buttonWidget = nullptr;

    QLabel *encoderLabel = nullptr;
    QLabel *buttonLabel = nullptr;


    // ========================================================
    // SETUP
    // ========================================================

    void setupBankConfiguration();

    void setupEncoderConfiguration();

    void setupButtonConfiguration();

    void setupBankCountSelection();

    void createBanks(int bankCount);

    void setupBankEncoders(
        BankWidget *bank,
        QTabWidget *encoderTabs,
        int bankNumber
        );


    // ========================================================
    // CONFIGURATION SYNCHRONIZATION
    // ========================================================

    void connectBankConfiguration(
        BankWidget *bank,
        int bankNumber
        );

    void connectEncoderConfiguration(
        EncoderWidget *encoder,
        int bankNumber,
        int encoderPosition
        );

    void connectButtonConfiguration();

    void loadBankConfiguration(
        BankWidget *bank,
        int bankNumber
        );

    void loadEncoderConfiguration(
        EncoderWidget *encoder,
        int bankNumber,
        int encoderPosition
        );

    void loadButtonConfiguration();


    // ========================================================
    // BANK MANAGEMENT
    // ========================================================

    void updateAvailableBankNames();

    QStringList buttonsUsingRemovedBanks(int newBankCount) const;

};
} // namespace Gui

#endif // CONFIGURATIONEDITOR_H