#include "encoderwidget.h"
#include "ui_encoderwidget.h"

#include <QColorDialog>
#include <QLineEdit>
#include <QCheckBox>
#include <QPushButton>
#include <QComboBox>
#include <QSpinBox>
#include <QLabel>
#include <QSignalBlocker>
#include <QSizePolicy>

namespace Gui
{
using namespace Configuration;

EncoderWidget::EncoderWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::EncoderWidget)
    , currentColor(Qt::lightGray)
    , bankColor(Qt::lightGray)
{
    ui->setupUi(this);


    // ========================================================
    // WIDGET SIZE POLICY
    // ========================================================

    setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Preferred
        );


    // ========================================================
    // OPTIONAL MIDI NOTE CONFIGURATION
    // ========================================================

    // -1 represents no MIDI Note.
    // 0 through 127 are valid MIDI Notes.

    ui->spinMidiNote->setRange(-1, 127);
    ui->spinMidiNote->setSpecialValueText("None");

    ui->spinButtonMidiNote->setRange(-1, 127);
    ui->spinButtonMidiNote->setSpecialValueText("None");

    // Encoder push button MIDI Note defaults to None.
    ui->spinButtonMidiNote->setValue(-1);


    // ========================================================
    // ENCODER NAME
    // ========================================================

    connect(ui->lineEditEncoderName,
            &QLineEdit::textChanged,
            this,
            &EncoderWidget::encoderNameChanged);


    // ========================================================
    // MIDI CONFIGURATION
    // ========================================================

    connect(ui->spinMidiChannel,
            qOverload<int>(&QSpinBox::valueChanged),
            this,
            [this]()
            {
                emit encoderMidiConfigurationChanged();
            });

    connect(ui->spinMidiNote,
            qOverload<int>(&QSpinBox::valueChanged),
            this,
            [this]()
            {
                emit encoderMidiConfigurationChanged();
            });

    // The minimum can never be higher than the maximum.
    // Each spin box therefore limits the range of the other one.

    connect(ui->spinMinimum,
            qOverload<int>(&QSpinBox::valueChanged),
            this,
            [this](int minValue)
            {
                ui->spinMaximum->setMinimum(minValue);

                emit encoderMidiConfigurationChanged();
            });

    connect(ui->spinMaximum,
            qOverload<int>(&QSpinBox::valueChanged),
            this,
            [this](int maxValue)
            {
                ui->spinMinimum->setMaximum(maxValue);

                emit encoderMidiConfigurationChanged();
            });


    // ========================================================
    // INDIVIDUAL LED COLOR ENABLE / DISABLE
    // ========================================================

    connect(ui->checkLedColor,
            &QCheckBox::toggled,
            this,
            [this](bool enabled)
            {
                updateLedColorState();
                updateColorPreview();

                emit ledColorEnabledChanged(enabled);
            });


    // ========================================================
    // LED COLOR SELECTION
    // ========================================================

    connect(ui->buttonChooseColor,
            &QPushButton::clicked,
            this,
            &EncoderWidget::chooseLedColor);


    // ========================================================
    // ENCODER BUTTON ACTIVATION
    // ========================================================

    connect(ui->checkEncoderButtonActive,
            &QCheckBox::toggled,
            this,
            [this]()
            {
                updateButtonState();

                emit buttonConfigurationChanged();
            });


    // ========================================================
    // ENCODER BUTTON CONFIGURATION
    // ========================================================

    connect(ui->lineEditButtonName,
            &QLineEdit::textChanged,
            this,
            [this]()
            {
                emit buttonConfigurationChanged();
            });

    connect(ui->spinButtonMidiNote,
            qOverload<int>(&QSpinBox::valueChanged),
            this,
            [this]()
            {
                emit buttonConfigurationChanged();
            });

    connect(ui->comboButtonFunction,
            qOverload<int>(&QComboBox::currentIndexChanged),
            this,
            [this]()
            {
                updateButtonState();

                emit buttonConfigurationChanged();
            });

    connect(ui->comboButtonMode,
            qOverload<int>(&QComboBox::currentIndexChanged),
            this,
            [this]()
            {
                emit buttonConfigurationChanged();
            });


    // ========================================================
    // INITIAL STATES
    // ========================================================

    updateLedColorState();

    updateColorPreview();

    updateButtonState();
}


EncoderWidget::~EncoderWidget()
{
    delete ui;
}


// ============================================================
// ENCODER NAME
// ============================================================

void EncoderWidget::setEncoderName(const QString &name)
{
    QSignalBlocker blocker(ui->lineEditEncoderName);

    ui->lineEditEncoderName->setText(name);
}


QString EncoderWidget::encoderName() const
{
    return ui->lineEditEncoderName->text();
}


// ============================================================
// MIDI CONFIGURATION
// ============================================================

void EncoderWidget::setMidiChannel(int channel)
{
    QSignalBlocker blocker(ui->spinMidiChannel);

    ui->spinMidiChannel->setValue(channel);
}


void EncoderWidget::setMidiNote(std::optional<uint8_t> note)
{
    QSignalBlocker blocker(ui->spinMidiNote);

    ui->spinMidiNote->setValue(
        note.has_value() ? static_cast<int>(*note) : -1
        );
}


void EncoderWidget::setMidiCCRange(int minValue, int maxValue)
{
    QSignalBlocker blockerMinimum(ui->spinMinimum);
    QSignalBlocker blockerMaximum(ui->spinMaximum);

    // Remove the old limits first, so every valid range can be loaded.

    ui->spinMinimum->setRange(0, 127);
    ui->spinMaximum->setRange(0, 127);

    ui->spinMinimum->setValue(minValue);
    ui->spinMaximum->setValue(maxValue);

    // Apply the limits that belong to the new range.

    ui->spinMinimum->setMaximum(maxValue);
    ui->spinMaximum->setMinimum(minValue);
}


int EncoderWidget::midiChannel() const
{
    return ui->spinMidiChannel->value();
}


std::optional<uint8_t> EncoderWidget::midiNote() const
{
    int note = ui->spinMidiNote->value();

    if (note == -1)
        return std::nullopt;

    return static_cast<uint8_t>(note);
}


int EncoderWidget::minMidiCCValue() const
{
    return ui->spinMinimum->value();
}


int EncoderWidget::maxMidiCCValue() const
{
    return ui->spinMaximum->value();
}


// ============================================================
// BANK LED COLOR ENABLE / DISABLE
// ============================================================

void EncoderWidget::setBankLedColorEnabled(bool enabled)
{
    bankLedColorActive = enabled;

    updateLedColorState();

    updateColorPreview();
}


// ============================================================
// BANK LED COLOR
// ============================================================

void EncoderWidget::setBankLedColor(const QColor &color)
{
    if (!color.isValid())
        return;

    bankColor = color;

    updateColorPreview();
}


// ============================================================
// INDIVIDUAL LED COLOR ENABLE / DISABLE
// ============================================================

void EncoderWidget::setIndividualLedColorEnabled(bool enabled)
{
    {
        QSignalBlocker blocker(ui->checkLedColor);

        ui->checkLedColor->setChecked(enabled);
    }

    updateLedColorState();

    updateColorPreview();
}


bool EncoderWidget::individualLedColorEnabled() const
{
    return ui->checkLedColor->isChecked();
}


// ============================================================
// INDIVIDUAL LED COLOR
// ============================================================

void EncoderWidget::setLedColor(const QColor &color)
{
    if (!color.isValid())
        return;

    currentColor = color;

    updateColorPreview();
}


QColor EncoderWidget::ledColor() const
{
    return currentColor;
}


// ============================================================
// UPDATE LED COLOR STATE
// ============================================================

void EncoderWidget::updateLedColorState()
{
    // Disable individual LED color when bank color is active.

    ui->checkLedColor->setEnabled(!bankLedColorActive);

    // Individual color selection is only available when enabled.

    ui->buttonChooseColor->setEnabled(
        !bankLedColorActive &&
        ui->checkLedColor->isChecked()
        );
}


// ============================================================
// UPDATE COLOR PREVIEW
// ============================================================

void EncoderWidget::updateColorPreview()
{
    QColor previewColor;

    // Bank color takes priority over individual color.

    if (bankLedColorActive) {

        previewColor = bankColor;

    } else if (ui->checkLedColor->isChecked()) {

        previewColor = currentColor;

    } else {

        previewColor = Qt::lightGray;
    }

    ui->colorPreview->setStyleSheet(
        QString("background-color: %1;")
            .arg(previewColor.name())
        );
}


// ============================================================
// CHOOSE INDIVIDUAL LED COLOR
// ============================================================

void EncoderWidget::chooseLedColor()
{
    QColor selectedColor = QColorDialog::getColor(
        currentColor,
        this,
        "Choose Encoder LED Color"
        );

    if (selectedColor.isValid()) {

        currentColor = selectedColor;

        updateColorPreview();

        emit ledColorChanged(currentColor);
    }
}


// ============================================================
// ENCODER BUTTON STATE
// ============================================================

void EncoderWidget::updateButtonState()
{
    bool buttonActive =
        ui->checkEncoderButtonActive->isChecked();

    bool encoderReset =
        ui->comboButtonFunction->currentIndex() == 0;


    // FORCE MOMENTARY WHEN ENCODER RESET IS SELECTED

    if (encoderReset) {

        QSignalBlocker blocker(ui->comboButtonMode);

        ui->comboButtonMode->setCurrentIndex(0);
    }


    // ENABLE / DISABLE BUTTON CONFIGURATION

    ui->lineEditButtonName->setEnabled(buttonActive);
    ui->labelButtonName->setEnabled(buttonActive);

    ui->spinButtonMidiNote->setEnabled(buttonActive);
    ui->labelButtonMidiNote->setEnabled(buttonActive);

    ui->comboButtonFunction->setEnabled(buttonActive);
    ui->labelButtonFunction->setEnabled(buttonActive);

    // Mode is only available when the button is active
    // and the selected function is not Encoder Reset.

    ui->comboButtonMode->setEnabled(
        buttonActive && !encoderReset
        );

    ui->labelButtonMode->setEnabled(
        buttonActive && !encoderReset
        );
}


// ============================================================
// SET ENCODER BUTTON CONFIGURATION
// ============================================================

void EncoderWidget::setButtonConfiguration(
    const ButtonConfiguration &config)
{
    QSignalBlocker blockerActive(ui->checkEncoderButtonActive);
    QSignalBlocker blockerName(ui->lineEditButtonName);
    QSignalBlocker blockerNote(ui->spinButtonMidiNote);
    QSignalBlocker blockerFunction(ui->comboButtonFunction);
    QSignalBlocker blockerMode(ui->comboButtonMode);


    // BUTTON ACTIVATION

    ui->checkEncoderButtonActive->setChecked(config.active);


    // BUTTON NAME

    ui->lineEditButtonName->setText(config.name);


    // MIDI NOTE

    ui->spinButtonMidiNote->setValue(
        config.midiNote.has_value()
            ? static_cast<int>(*config.midiNote)
            : -1
        );


    // FUNCTION

    if (config.function == ButtonFunction::ENCODER_RESET) {

        ui->comboButtonFunction->setCurrentIndex(0);

    } else {

        ui->comboButtonFunction->setCurrentIndex(1);
    }


    // MODE

    if (config.mode == ButtonMode::ON_OFF) {

        ui->comboButtonMode->setCurrentIndex(1);

    } else {

        ui->comboButtonMode->setCurrentIndex(0);
    }


    updateButtonState();
}


// ============================================================
// GET ENCODER BUTTON CONFIGURATION
// ============================================================

EncoderWidget::ButtonConfiguration
EncoderWidget::buttonConfiguration() const
{
    ButtonConfiguration config;


    // BUTTON ACTIVATION

    config.active =
        ui->checkEncoderButtonActive->isChecked();


    // BUTTON NAME

    config.name =
        ui->lineEditButtonName->text().trimmed();


    // MIDI NOTE

    int note = ui->spinButtonMidiNote->value();

    if (note == -1)
        config.midiNote = std::nullopt;
    else
        config.midiNote = static_cast<uint8_t>(note);


    // FUNCTION

    if (ui->comboButtonFunction->currentIndex() == 0) {

        config.function = ButtonFunction::ENCODER_RESET;

    } else {

        config.function = ButtonFunction::NOTE;
    }


    // MODE

    if (ui->comboButtonMode->currentIndex() == 1) {

        config.mode = ButtonMode::ON_OFF;

    } else {

        config.mode = ButtonMode::MOMENTARY;
    }


    return config;
}
} // namespace Gui
