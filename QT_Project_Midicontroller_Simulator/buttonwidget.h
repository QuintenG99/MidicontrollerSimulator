#ifndef BUTTONWIDGET_H
#define BUTTONWIDGET_H

#include <QWidget>
#include <QString>
#include <QStringList>
#include <QList>

#include <array>
#include <optional>
#include <cstdint>

#include "buttonfunction.h"
#include "buttonmode.h"

class QCheckBox;
class QSpinBox;

namespace Ui {
class ButtonWidget;
}

namespace Gui
{
class ButtonWidget : public QWidget
{
    Q_OBJECT

public:

    explicit ButtonWidget(QWidget *parent = nullptr);
    ~ButtonWidget();


    // ========================================================
    // BUTTON CONFIGURATION
    // ========================================================

    struct ButtonConfiguration
    {
        QString name;

        uint8_t midiChannel = 1;
        std::optional<uint8_t> midiNote = std::nullopt;

        Configuration::ButtonFunction function = Configuration::ButtonFunction::NOTE;

        Configuration::ButtonMode mode = Configuration::ButtonMode::MOMENTARY;

        int targetBank = 1;

        bool active = false;

        bool resetCurrentBank = false;

        bool resetAllBanks = false;

        QList<int> resetBanks;
    };


    // ========================================================
    // SET BUTTON CONFIGURATION
    // ========================================================

    void setButtonConfiguration(
        int buttonNumber,
        const ButtonConfiguration &config
        );

    void setMultifunctionalButtonConfiguration(
        const ButtonConfiguration &config
        );


    // ========================================================
    // GET BUTTON CONFIGURATION
    // ========================================================

    ButtonConfiguration buttonConfiguration(int buttonNumber) const;

    ButtonConfiguration multifunctionalButtonConfiguration() const;


    // ========================================================
    // ACTIVE BUTTONS
    // ========================================================

    bool isButtonActive(int buttonNumber) const;

    bool isMultifunctionalActive() const;

    QList<int> activeButtons() const;


    // ========================================================
    // AVAILABLE BANKS
    // ========================================================

    void setAvailableBanks(const QStringList &bankNames);


signals:

    // ========================================================
    // BUTTON CONFIGURATION
    // ========================================================

    void buttonConfigurationChanged(int buttonNumber);

    void multifunctionalConfigurationChanged();


    // ========================================================
    // BUTTON ACTIVATION
    // ========================================================

    void buttonActiveChanged(int buttonNumber, bool active);

    void multifunctionalActiveChanged(bool active);


private:

    Ui::ButtonWidget *ui;


    // ========================================================
    // BUTTON SELECTION
    // ========================================================

    void setupMidiChannels();
    void setupButtonSelection();

    void updateButtonTabs();

    void updateButtonActiveState(int buttonNumber, bool active);

    void updateMultifunctionalActiveState(bool active);


    // ========================================================
    // BUTTON NAME MANAGEMENT
    // ========================================================

    void setupButtonNames();

    void updateButtonTabName(int buttonNumber);

    void updateMultifunctionalTabName();


    // ========================================================
    // BUTTON STATE MANAGEMENT
    // ========================================================

    void updateButtonState(int buttonNumber);

    void updateMultifunctionalButtonState();


    // ========================================================
    // BUTTON CONNECTIONS
    // ========================================================

    void setupButtonConnections();

    void setupMultifunctionalButtonConnections();


    // ========================================================
    // BANK RESET CONFIGURATION
    // ========================================================

    void setupBankResetConfiguration();

    void updateBankResetVisibility();

    void updateBankResetSelection();

    void updateBankResetBanks();


    // ========================================================
    // BANK RESET VARIABLES
    // ========================================================

    QStringList availableBankNames;

    QCheckBox *checkResetCurrentBank = nullptr;

    QCheckBox *checkResetAllBanks = nullptr;

    QList<QCheckBox*> bankResetCheckboxes;


    // ========================================================
    // MIDI CHANNELS
    // ========================================================

    // Index 0 to 7: regular buttons, index 8: multifunctional button
    std::array<QSpinBox*, 9> midiChannelSpins{};


    // ========================================================
    // CONFIGURATION RETRIEVAL
    // ========================================================

    ButtonConfiguration getButtonConfiguration(int buttonNumber) const;

    ButtonConfiguration getMultifunctionalConfiguration() const;

};
} // namespace Gui

#endif // BUTTONWIDGET_H