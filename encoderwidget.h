#ifndef ENCODERWIDGET_H
#define ENCODERWIDGET_H

#include <QWidget>
#include <QString>
#include <QColor>


namespace Ui {
class EncoderWidget;
}


class EncoderWidget : public QWidget
{
    Q_OBJECT

public:

    explicit EncoderWidget(QWidget *parent = nullptr);
    ~EncoderWidget();


    // ========================================================
    // ENCODER NAME
    // ========================================================

    void setEncoderName(const QString &name);

    QString encoderName() const;


    // ========================================================
    // BANK LED COLOR
    // ========================================================

    void setBankLedColorEnabled(bool enabled);

    void setBankLedColor(const QColor &color);


    // ========================================================
    // INDIVIDUAL LED COLOR
    // ========================================================

    QColor ledColor() const;


    // ========================================================
    // ENCODER BUTTON FUNCTION
    // ========================================================

    enum class ButtonFunction {
        EncoderReset,
        MidiButton
    };


    // ========================================================
    // ENCODER BUTTON MODE
    // ========================================================

    enum class ButtonMode {
        Momentary,
        OnOff
    };


    // ========================================================
    // ENCODER BUTTON CONFIGURATION
    // ========================================================

    struct ButtonConfiguration
    {
        QString name;

        int midiNote = 60;

        ButtonFunction function = ButtonFunction::EncoderReset;

        ButtonMode mode = ButtonMode::Momentary;
    };


    // ========================================================
    // ENCODER BUTTON CONFIGURATION GETTER
    // ========================================================

    ButtonConfiguration buttonConfiguration() const;


signals:

    // ========================================================
    // ENCODER NAME
    // ========================================================

    void encoderNameChanged(const QString &name);


    // ========================================================
    // INDIVIDUAL LED COLOR
    // ========================================================

    void ledColorChanged(const QColor &color);


    // ========================================================
    // ENCODER BUTTON CONFIGURATION
    // ========================================================

    void buttonConfigurationChanged();


private:

    Ui::EncoderWidget *ui;


    // ========================================================
    // LED COLOR VARIABLES
    // ========================================================

    QColor currentColor;

    QColor bankColor;

    bool bankLedColorActive = false;


    // ========================================================
    // LED COLOR FUNCTIONS
    // ========================================================

    void updateLedColorState();

    void updateColorPreview();

    void chooseLedColor();


    // ========================================================
    // ENCODER BUTTON FUNCTIONS
    // ========================================================

    void updateButtonState();

};

#endif // ENCODERWIDGET_H
