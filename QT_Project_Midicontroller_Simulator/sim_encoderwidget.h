#ifndef SIM_ENCODERWIDGET_H
#define SIM_ENCODERWIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <QPoint>
#include <cstdint>

#include "sim_encoder.h"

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
    void midiMessageCreated(const MidiMessage& message);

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

    qreal rotationAngle;

    static constexpr int PIXELS_PER_STEP = 8;
};

#endif // SIM_ENCODERWIDGET_H