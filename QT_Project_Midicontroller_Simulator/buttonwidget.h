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
    // KNOPCONFIGURATIE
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
    // KNOPCONFIGURATIE INSTELLEN
    // ========================================================

    void setButtonConfiguration(
        int buttonNumber,
        const ButtonConfiguration &config
        );

    void setMultifunctionalButtonConfiguration(
        const ButtonConfiguration &config
        );

    // ========================================================
    // KNOPCONFIGURATIE OPVRAGEN
    // ========================================================

    ButtonConfiguration buttonConfiguration(int buttonNumber) const;

    ButtonConfiguration multifunctionalButtonConfiguration() const;

    // ========================================================
    // ACTIEVE KNOPPEN
    // ========================================================

    bool isButtonActive(int buttonNumber) const;

    bool isMultifunctionalActive() const;

    QList<int> activeButtons() const;

    // ========================================================
    // BESCHIKBARE BANKEN
    // ========================================================

    void setAvailableBanks(const QStringList &bankNames);

signals:

    // ========================================================
    // KNOPCONFIGURATIE
    // ========================================================

    void buttonConfigurationChanged(int buttonNumber);

    void multifunctionalConfigurationChanged();

    // ========================================================
    // KNOP ACTIVEREN
    // ========================================================

    void buttonActiveChanged(int buttonNumber, bool active);

    void multifunctionalActiveChanged(bool active);

private:

    Ui::ButtonWidget *ui;

    // ========================================================
    // KEUZE VAN DE KNOPPEN
    // ========================================================

    void setupMidiChannels();
    void setupButtonSelection();

    void updateButtonTabs();

    void updateButtonActiveState(int buttonNumber, bool active);

    void updateMultifunctionalActiveState(bool active);

    // ========================================================
    // BEHEER VAN DE KNOPNAMEN
    // ========================================================

    void setupButtonNames();

    void updateButtonTabName(int buttonNumber);

    void updateMultifunctionalTabName();

    // ========================================================
    // BEHEER VAN DE KNOPTOESTAND
    // ========================================================

    void updateButtonState(int buttonNumber);

    void updateMultifunctionalButtonState();

    // ========================================================
    // VERBINDINGEN VAN DE KNOPPEN
    // ========================================================

    void setupButtonConnections();

    void setupMultifunctionalButtonConnections();

    // ========================================================
    // CONFIGURATIE VAN BANK RESET
    // ========================================================

    void setupBankResetConfiguration();

    void updateBankResetVisibility();

    void updateBankResetSelection();

    void updateBankResetBanks();

    // ========================================================
    // VARIABELEN VAN BANK RESET
    // ========================================================

    QStringList availableBankNames;

    QCheckBox *checkResetCurrentBank = nullptr;

    QCheckBox *checkResetAllBanks = nullptr;

    QList<QCheckBox*> bankResetCheckboxes;

    // ========================================================
    // MIDI-KANALEN
    // ========================================================

    // Index 0 tot 7: gewone knoppen, index 8: multifunctionele knop
    std::array<QSpinBox*, 9> midiChannelSpins{};

    // ========================================================
    // CONFIGURATIE OPVRAGEN
    // ========================================================

    ButtonConfiguration getButtonConfiguration(int buttonNumber) const;

    ButtonConfiguration getMultifunctionalConfiguration() const;

};
} // namespace Gui

#endif // BUTTONWIDGET_H