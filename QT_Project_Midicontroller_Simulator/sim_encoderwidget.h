#ifndef SIM_ENCODERWIDGET_H
#define SIM_ENCODERWIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <QPoint>
#include <cstdint>

#include "sim_encoder.h"

namespace Simulation
{
// Vereiste 51: useful Qt class (self made)
// Qt heeft geen eindeloze draaiknop zoals op mijn controller. Deze eigen widget tekent de knop in paintEvent()
// en zet een sleepbeweging van de muis om in stappen voor de Sim_Encoder.
class Sim_EncoderWidget : public QWidget
{
    Q_OBJECT

public:
    // Constructor
    explicit Sim_EncoderWidget(
        Sim_Encoder* encoder,
        QWidget* parent = nullptr
        );

    // Getter
    uint16_t getID() const;

    // Verbindt de draaiknop met een encoder van een andere bank
    void setEncoder(Sim_Encoder* newEncoder);

signals:
    // Melding dat er aan een encoder gedraaid is
    void encoderRotated(uint16_t id, int steps);
    void midiMessageCreated(const Midi::MidiMessage& message);

    // Er is op de draaiknop gedrukt zonder te draaien
    void knobClicked();

protected:
    // Bediening met de muis
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

    // Visuele weergave
    void paintEvent(QPaintEvent* event) override;

private:
    // nullptr als deze encoder niet actief is in de bank
    Sim_Encoder* encoder;

    bool dragging;
    int lastMouseY;
    int accumulatedMovement;

    // True zolang een druk nog een klik kan worden
    bool clickPossible;

    qreal knobRadius() const;

    qreal rotationAngle;

    static constexpr int PIXELS_PER_STEP = 8;
};
} // namespace Simulation

#endif // SIM_ENCODERWIDGET_H