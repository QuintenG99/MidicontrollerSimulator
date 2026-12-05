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


EncoderWidget::EncoderWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::EncoderWidget)
    , currentColor(Qt::lightGray)
    , bankColor(Qt::lightGray)
{
    ui->setupUi(this);


    // ========================================================
    // ENCODER NAME
    // ========================================================

    connect(ui->lineEditEncoderName,
            &QLineEdit::textChanged,
            this,
            &EncoderWidget::encoderNameChanged);


    // ========================================================
    // LED COLOR ENABLE / DISABLE
    // ========================================================

    connect(ui->checkLedColor,
            &QCheckBox::toggled,
            this,
            [this]()
            {
                updateLedColorState();
                updateColorPreview();
            });


    // ========================================================
    // LED COLOR SELECTION
    // ========================================================

    connect(ui->buttonChooseColor,
            &QPushButton::clicked,
            this,
            &EncoderWidget::chooseLedColor);


    // ========================================================
    // ENCODER BUTTON CONFIGURATION
    // ========================================================

    // BUTTON NAME

    connect(ui->lineEditButtonName,
            &QLineEdit::textChanged,
            this,
            [this]()
            {
                emit buttonConfigurationChanged();
            });


    // BUTTON MIDI NOTE

    connect(ui->spinButtonMidiNote,
            qOverload<int>(&QSpinBox::valueChanged),
            this,
            [this]()
            {
                emit buttonConfigurationChanged();
            });


    // BUTTON FUNCTION

    connect(ui->comboButtonFunction,
            qOverload<int>(&QComboBox::currentIndexChanged),
            this,
            [this]()
            {
                updateButtonState();

                emit buttonConfigurationChanged();
            });


    // BUTTON MODE

    connect(ui->comboButtonMode,
            qOverload<int>(&QComboBox::currentIndexChanged),
            this,
            [this]()
            {
                emit buttonConfigurationChanged();
            });


    // INITIAL STATES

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
    ui->lineEditEncoderName->setText(name);
}


QString EncoderWidget::encoderName() const
{
    return ui->lineEditEncoderName->text();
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
    if (!color.isValid()) {
        return;
    }

    bankColor = color;

    if (bankLedColorActive) {
        updateColorPreview();
    }
}


// ============================================================
// INDIVIDUAL LED COLOR
// ============================================================

void EncoderWidget::updateLedColorState()
{
    bool individualColorAvailable = !bankLedColorActive;

    ui->checkLedColor->setEnabled(individualColorAvailable);

    ui->buttonChooseColor->setEnabled(
        individualColorAvailable
        && ui->checkLedColor->isChecked()
        );
}


// ============================================================
// UPDATE COLOR PREVIEW
// ============================================================

void EncoderWidget::updateColorPreview()
{
    QColor previewColor;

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
    if (bankLedColorActive) {
        return;
    }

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
// GET INDIVIDUAL LED COLOR
// ============================================================

QColor EncoderWidget::ledColor() const
{
    return currentColor;
}


// ============================================================
// ENCODER BUTTON STATE
// ============================================================

void EncoderWidget::updateButtonState()
{
    bool encoderReset =
        ui->comboButtonFunction->currentIndex() == 0;


    // FORCE MOMENTARY WHEN ENCODER RESET IS SELECTED

    if (encoderReset) {

        QSignalBlocker blocker(ui->comboButtonMode);

        ui->comboButtonMode->setCurrentIndex(0);
    }


    // ENABLE / DISABLE MODE

    ui->comboButtonMode->setEnabled(!encoderReset);

    ui->labelButtonMode->setEnabled(!encoderReset);
}


// ============================================================
// ENCODER BUTTON CONFIGURATION
// ============================================================

EncoderWidget::ButtonConfiguration
EncoderWidget::buttonConfiguration() const
{
    ButtonConfiguration config;


    // BUTTON NAME

    config.name =
        ui->lineEditButtonName->text().trimmed();


    // MIDI NOTE

    config.midiNote =
        ui->spinButtonMidiNote->value();


    // FUNCTION

    if (ui->comboButtonFunction->currentIndex() == 0) {

        config.function = ButtonFunction::EncoderReset;

    } else {

        config.function = ButtonFunction::MidiButton;
    }


    // MODE

    if (ui->comboButtonMode->currentIndex() == 1) {

        config.mode = ButtonMode::OnOff;

    } else {

        config.mode = ButtonMode::Momentary;
    }


    return config;
}