#include "sim_encoderwidget.h"

#include <QPainter>
#include <QColor>
#include <QPen>
#include <QBrush>
#include <QtMath>
#include <QDebug>

// Constructor
Sim_EncoderWidget::Sim_EncoderWidget(
    Sim_Encoder& encoder,
    QWidget* parent
    )
    : QWidget(parent),
    encoder(encoder),
    dragging(false),
    lastMouseY(0),
    accumulatedMovement(0),
    rotationAngle(0.0)
{
    setMinimumSize(100, 100);
    setMaximumSize(160, 160);

    setSizePolicy(
        QSizePolicy::Preferred,
        QSizePolicy::Preferred
        );

    setCursor(Qt::OpenHandCursor);
    setMouseTracking(false);
}

// Getter
uint16_t Sim_EncoderWidget::getID() const
{
    return encoder.getID();
}

// Mouse interaction
void Sim_EncoderWidget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        dragging = true;
        lastMouseY = event->position().toPoint().y();

        accumulatedMovement = 0;

        setCursor(Qt::ClosedHandCursor);

        event->accept();
        return;
    }

    QWidget::mousePressEvent(event);
}

void Sim_EncoderWidget::mouseMoveEvent(QMouseEvent* event)
{
    if (!dragging)
    {
        QWidget::mouseMoveEvent(event);
        return;
    }

    int currentMouseY = event->position().toPoint().y();

    int movement = lastMouseY - currentMouseY;

    lastMouseY = currentMouseY;

    accumulatedMovement += movement;

    int steps = accumulatedMovement / PIXELS_PER_STEP;

    if (steps != 0)
    {
        accumulatedMovement -= steps * PIXELS_PER_STEP;

        // Update the simulated encoder
        if (encoder.rotate(steps))
        {
            std::optional<MidiMessage> message = encoder.createMessage();

            if (message.has_value())
            {
                qDebug()    << "CC | channel"   << message->getChannel()
                            << "| nr"           << message->getNumber()
                            << "| value"           << message->getValue();
            }
        }

        // Update visual rotation
        rotationAngle += steps * 12.0;

        while (rotationAngle >= 360.0)
        {
            rotationAngle -= 360.0;
        }

        while (rotationAngle < 0.0)
        {
            rotationAngle += 360.0;
        }

        // Notify Controller
        emit encoderRotated(
            encoder.getID(),
            steps
            );

        update();
    }

    event->accept();
}

void Sim_EncoderWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && dragging)
    {
        dragging = false;

        setCursor(Qt::OpenHandCursor);

        event->accept();
        return;
    }

    QWidget::mouseReleaseEvent(event);
}

// Visual representation
void Sim_EncoderWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    QPointF center(
        width() / 2.0,
        height() / 2.0
        );

    qreal radius = qMin(width(), height()) * 0.38;

    // Draw encoder body
    painter.setPen(
        QPen(QColor(35, 35, 35), 2)
        );

    painter.setBrush(
        QColor(65, 65, 65)
        );

    painter.drawEllipse(
        center,
        radius,
        radius
        );

    // Draw encoder indicator
    painter.save();

    painter.translate(center);
    painter.rotate(rotationAngle);

    painter.setPen(
        QPen(QColor(230, 230, 230), 4)
        );

    painter.drawLine(
        QPointF(0, -radius * 0.65),
        QPointF(0, -radius * 0.95)
        );

    painter.restore();

    // Draw center
    painter.setPen(Qt::NoPen);

    painter.setBrush(
        QColor(45, 45, 45)
        );

    painter.drawEllipse(
        center,
        radius * 0.15,
        radius * 0.15
        );
}