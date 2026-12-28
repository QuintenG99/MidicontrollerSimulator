#ifndef ENCODERWIDGET_H
#define ENCODERWIDGET_H

#include <QWidget>
#include <QString>
#include <QColor>

#include <cstdint>
#include <optional>

#include "buttonfunction.h"
#include "buttonmode.h"

namespace Ui {
class EncoderWidget;
}

namespace Gui
{
class EncoderWidget : public QWidget
{
    Q_OBJECT

public:

    explicit EncoderWidget(QWidget *parent = nullptr);
    ~EncoderWidget();

    // ENCODER NAME
    void setEncoderName(const QString &name);
    QString encoderName() const;

    // MIDI CONFIGURATION
    void setMidiChannel(int channel);
    void setMidiNote(std::optional<uint8_t> note);
    void setMidiCCRange(int minValue, int maxValue);

    int midiChannel() const;
    std::optional<uint8_t> midiNote() const;

    int minMidiCCValue() const;
    int maxMidiCCValue() const;

    // BANK LED COLOR
    void setBankLedColorEnabled(bool enabled);
    void setBankLedColor(const QColor &color);

    // INDIVIDUAL LED COLOR
    void setIndividualLedColorEnabled(bool enabled);
    void setLedColor(const QColor &color);

    bool individualLedColorEnabled() const;
    QColor ledColor() const;

    // ENCODER BUTTON CONFIGURATION
    struct ButtonConfiguration
    {
        bool active = false;
        QString name;
        std::optional<uint8_t> midiNote = std::nullopt;
        Configuration::ButtonFunction function = Configuration::ButtonFunction::ENCODER_RESET;
        Configuration::ButtonMode mode = Configuration::ButtonMode::MOMENTARY;
    };

    void setButtonConfiguration(const ButtonConfiguration &config);
    ButtonConfiguration buttonConfiguration() const;

signals:
    void encoderNameChanged(const QString &name);
    void encoderMidiConfigurationChanged();
    void ledColorEnabledChanged(bool enabled);
    void ledColorChanged(const QColor &color);
    void buttonConfigurationChanged();

private:
    Ui::EncoderWidget *ui;
    QColor currentColor;
    QColor bankColor;
    bool bankLedColorActive = false;

    void updateLedColorState();
    void updateColorPreview();
    void chooseLedColor();
    void updateButtonState();
};
} // namespace Gui

#endif // ENCODERWIDGET_H