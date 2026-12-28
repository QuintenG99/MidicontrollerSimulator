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

    // Connect the knob to an encoder of another bank
    void setEncoder(Sim_Encoder* newEncoder);

signals:
    // Encoder rotation notification
    void encoderRotated(uint16_t id, int steps);
    void midiMessageCreated(const Midi::MidiMessage& message);

    // The knob was pressed without turning it
    void knobClicked();

protected:
    // Mouse interaction
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

    // Visual representation
    void paintEvent(QPaintEvent* event) override;

private:
    // nullptr when this encoder is not active in the bank
    Sim_Encoder* encoder;

    bool dragging;
    int lastMouseY;
    int accumulatedMovement;

    // True while a press can still become a click
    bool clickPossible;

    qreal knobRadius() const;

    qreal rotationAngle;

    static constexpr int PIXELS_PER_STEP = 8;
};
} // namespace Simulation

#endif // SIM_ENCODERWIDGET_H