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
    // GROOTTE VAN DE WIDGET
    // ========================================================

    setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Preferred
        );

    // ========================================================
    // CONFIGURATIE VAN DE OPTIONELE MIDI-NOOT
    // ========================================================

    // -1 betekent geen MIDI-noot.
    // 0 tot en met 127 zijn geldige MIDI-noten.

    ui->spinMidiNote->setRange(-1, 127);
    ui->spinMidiNote->setSpecialValueText("None");

    ui->spinButtonMidiNote->setRange(-1, 127);
    ui->spinButtonMidiNote->setSpecialValueText("None");

    // De MIDI-noot van de encoderknop staat standaard op None.
    ui->spinButtonMidiNote->setValue(-1);

    // ========================================================
    // NAAM VAN DE ENCODER
    // ========================================================

    connect(ui->lineEditEncoderName,
            &QLineEdit::textChanged,
            this,
            &EncoderWidget::encoderNameChanged);

    // ========================================================
    // MIDI-CONFIGURATIE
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

    // Het minimum kan nooit hoger zijn dan het maximum.
    // Daarom begrenst elk invoerveld het bereik van het andere.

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
    // EIGEN LEDKLEUR AAN / UIT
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
    // LEDKLEUR KIEZEN
    // ========================================================

    connect(ui->buttonChooseColor,
            &QPushButton::clicked,
            this,
            &EncoderWidget::chooseLedColor);

    // ========================================================
    // ENCODERKNOP ACTIVEREN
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
    // CONFIGURATIE VAN DE ENCODERKNOP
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
    // BEGINTOESTAND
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
// NAAM VAN DE ENCODER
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
// MIDI-CONFIGURATIE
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

    // Haal eerst de oude grenzen weg, zodat elk geldig bereik geladen kan worden.

    ui->spinMinimum->setRange(0, 127);
    ui->spinMaximum->setRange(0, 127);

    ui->spinMinimum->setValue(minValue);
    ui->spinMaximum->setValue(maxValue);

    // Stel de grenzen in die bij het nieuwe bereik horen.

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
// LEDKLEUR VAN DE BANK AAN / UIT
// ============================================================

void EncoderWidget::setBankLedColorEnabled(bool enabled)
{
    bankLedColorActive = enabled;

    updateLedColorState();

    updateColorPreview();
}

// ============================================================
// LEDKLEUR VAN DE BANK
// ============================================================

void EncoderWidget::setBankLedColor(const QColor &color)
{
    if (!color.isValid())
        return;

    bankColor = color;

    updateColorPreview();
}

// ============================================================
// EIGEN LEDKLEUR AAN / UIT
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
// EIGEN LEDKLEUR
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
// TOESTAND VAN DE LEDKLEUR BIJWERKEN
// ============================================================

void EncoderWidget::updateLedColorState()
{
    // Schakel de eigen ledkleur uit als de kleur van de bank actief is.

    ui->checkLedColor->setEnabled(!bankLedColorActive);

    // Een eigen kleur kiezen kan alleen als dat ingeschakeld is.

    ui->buttonChooseColor->setEnabled(
        !bankLedColorActive &&
        ui->checkLedColor->isChecked()
        );
}

// ============================================================
// KLEURVOORBEELD BIJWERKEN
// ============================================================

void EncoderWidget::updateColorPreview()
{
    QColor previewColor;

    // De kleur van de bank gaat voor op de eigen kleur.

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
// EIGEN LEDKLEUR KIEZEN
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
// TOESTAND VAN DE ENCODERKNOP
// ============================================================

void EncoderWidget::updateButtonState()
{
    bool buttonActive =
        ui->checkEncoderButtonActive->isChecked();

    bool encoderReset =
        ui->comboButtonFunction->currentIndex() == 0;

    // MOMENTARY VERPLICHT ALS ENCODER RESET GEKOZEN IS

    if (encoderReset) {

        QSignalBlocker blocker(ui->comboButtonMode);

        ui->comboButtonMode->setCurrentIndex(0);
    }

    // KNOPCONFIGURATIE IN- / UITSCHAKELEN

    ui->lineEditButtonName->setEnabled(buttonActive);
    ui->labelButtonName->setEnabled(buttonActive);

    ui->spinButtonMidiNote->setEnabled(buttonActive);
    ui->labelButtonMidiNote->setEnabled(buttonActive);

    ui->comboButtonFunction->setEnabled(buttonActive);
    ui->labelButtonFunction->setEnabled(buttonActive);

    // De modus is alleen beschikbaar als de knop actief is
    // en de gekozen functie niet Encoder Reset is.

    ui->comboButtonMode->setEnabled(
        buttonActive && !encoderReset
        );

    ui->labelButtonMode->setEnabled(
        buttonActive && !encoderReset
        );
}

// ============================================================
// CONFIGURATIE VAN DE ENCODERKNOP INSTELLEN
// ============================================================

void EncoderWidget::setButtonConfiguration(
    const ButtonConfiguration &config)
{
    QSignalBlocker blockerActive(ui->checkEncoderButtonActive);
    QSignalBlocker blockerName(ui->lineEditButtonName);
    QSignalBlocker blockerNote(ui->spinButtonMidiNote);
    QSignalBlocker blockerFunction(ui->comboButtonFunction);
    QSignalBlocker blockerMode(ui->comboButtonMode);

    // KNOP ACTIVEREN

    ui->checkEncoderButtonActive->setChecked(config.active);

    // NAAM VAN DE KNOP

    ui->lineEditButtonName->setText(config.name);

    // MIDI-NOOT

    ui->spinButtonMidiNote->setValue(
        config.midiNote.has_value()
            ? static_cast<int>(*config.midiNote)
            : -1
        );

    // FUNCTIE

    if (config.function == ButtonFunction::ENCODER_RESET) {

        ui->comboButtonFunction->setCurrentIndex(0);

    } else {

        ui->comboButtonFunction->setCurrentIndex(1);
    }

    // MODUS

    if (config.mode == ButtonMode::ON_OFF) {

        ui->comboButtonMode->setCurrentIndex(1);

    } else {

        ui->comboButtonMode->setCurrentIndex(0);
    }

    updateButtonState();
}

// ============================================================
// CONFIGURATIE VAN DE ENCODERKNOP OPVRAGEN
// ============================================================

EncoderWidget::ButtonConfiguration
EncoderWidget::buttonConfiguration() const
{
    ButtonConfiguration config;

    // KNOP ACTIVEREN

    config.active =
        ui->checkEncoderButtonActive->isChecked();

    // NAAM VAN DE KNOP

    config.name =
        ui->lineEditButtonName->text().trimmed();

    // MIDI-NOOT

    int note = ui->spinButtonMidiNote->value();

    if (note == -1)
        config.midiNote = std::nullopt;
    else
        config.midiNote = static_cast<uint8_t>(note);

    // FUNCTIE

    if (ui->comboButtonFunction->currentIndex() == 0) {

        config.function = ButtonFunction::ENCODER_RESET;

    } else {

        config.function = ButtonFunction::NOTE;
    }

    // MODUS

    if (ui->comboButtonMode->currentIndex() == 1) {

        config.mode = ButtonMode::ON_OFF;

    } else {

        config.mode = ButtonMode::MOMENTARY;
    }

    return config;
}
} // namespace Gui
