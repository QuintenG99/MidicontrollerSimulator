#ifndef BUTTONWIDGET_H
#define BUTTONWIDGET_H

#include <QWidget>
#include <QString>
#include <QStringList>
#include <QList>


class QCheckBox;


namespace Ui {
class ButtonWidget;
}


class ButtonWidget : public QWidget
{
    Q_OBJECT

public:

    explicit ButtonWidget(QWidget *parent = nullptr);
    ~ButtonWidget();


    // ========================================================
    // BUTTON FUNCTIONS
    // ========================================================

    enum class ButtonFunction {
        MidiButton,
        BankChange,
        BankReset
    };


    // ========================================================
    // BUTTON MODES
    // ========================================================

    enum class ButtonMode {
        Momentary,
        OnOff
    };


    // ========================================================
    // BUTTON CONFIGURATION
    // ========================================================

    struct ButtonConfiguration
    {
        QString name;

        int midiNote = 60;

        ButtonFunction function = ButtonFunction::MidiButton;

        ButtonMode mode = ButtonMode::Momentary;

        int targetBank = 1;

        bool active = false;

        // BANK RESET CONFIGURATION

        bool resetCurrentBank = false;

        bool resetAllBanks = false;

        QList<int> resetBanks;
    };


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
    // CONFIGURATION RETRIEVAL
    // ========================================================

    ButtonConfiguration getButtonConfiguration(int buttonNumber) const;

    ButtonConfiguration getMultifunctionalConfiguration() const;

};

#endif // BUTTONWIDGET_H