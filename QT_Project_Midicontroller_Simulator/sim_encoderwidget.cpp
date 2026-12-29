#include "sim_encoderwidget.h"

#include <QPainter>
#include <QColor>
#include <QPen>
#include <QBrush>
#include <QLineF>
#include <QtMath>

namespace Simulation
{
using namespace Midi;

// Constructor
Sim_EncoderWidget::Sim_EncoderWidget(
    Sim_Encoder* encoder,
    QWidget* parent
    )
    : QWidget(parent),
    encoder(encoder),
    dragging(false),
    lastMouseY(0),
    accumulatedMovement(0),
    clickPossible(false),
    rotationAngle(0.0)
{
    setMinimumSize(60, 60);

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
    return encoder != nullptr ? encoder->getID() : 0;
}

void Sim_EncoderWidget::setEncoder(Sim_Encoder* newEncoder)
{
    encoder = newEncoder;
}

qreal Sim_EncoderWidget::knobRadius() const
{
    return qMin(width(), height()) * 0.21;
}

// Bediening met de muis
void Sim_EncoderWidget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        dragging = true;
        lastMouseY = event->position().toPoint().y();

        accumulatedMovement = 0;

        // Alleen op de draaiknop zelf kan gedrukt worden, niet op de leds errond
        const QPointF center(width() / 2.0, height() / 2.0);

        clickPossible =
            QLineF(center, event->position()).length() <= knobRadius();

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

        clickPossible = false;

        // Werk de gesimuleerde encoder bij
        if (encoder != nullptr && encoder->rotate(steps))
        {
            std::optional<MidiMessage> message = encoder->createMessage();

            if (message.has_value())
            {
                emit midiMessageCreated(*message);
            }
        }

        // Werk de getekende draaiing bij
        rotationAngle += steps * 12.0;

        while (rotationAngle >= 360.0)
        {
            rotationAngle -= 360.0;
        }

        while (rotationAngle < 0.0)
        {
            rotationAngle += 360.0;
        }

        // Breng de controller op de hoogte
        if (encoder != nullptr)
        {
            emit encoderRotated(
                encoder->getID(),
                steps
                );
        }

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

        if (clickPossible)
        {
            emit knobClicked();
        }

        event->accept();
        return;
    }

    QWidget::mouseReleaseEvent(event);
}

// Visuele weergave
void Sim_EncoderWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    QPointF center(
        width() / 2.0,
        height() / 2.0
        );

    const qreal radius = knobRadius();

    // Teken de brede onderkant van de draaiknop
    painter.setPen(QPen(QColor(8, 8, 8), 1));
    painter.setBrush(QColor(38, 39, 43));
    painter.drawEllipse(center, radius, radius);

    painter.save();

    painter.translate(center);
    painter.rotate(rotationAngle);

    // Teken de griplijnen
    painter.setPen(QPen(QColor(20, 20, 22), radius * 0.07));

    for (int i = 0; i < 18; ++i)
    {
        painter.drawLine(
            QPointF(0, -radius * 0.80),
            QPointF(0, -radius * 0.96)
            );

        painter.rotate(20);
    }

    // Teken de bovenkant van de draaiknop
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(56, 58, 64));
    painter.drawEllipse(QPointF(0, 0), radius * 0.76, radius * 0.76);

    // Teken de witte streep
    painter.setPen(
        QPen(QColor(235, 230, 215), radius * 0.16, Qt::SolidLine, Qt::RoundCap)
        );

    painter.drawLine(
        QPointF(0, -radius * 0.30),
        QPointF(0, -radius * 0.86)
        );

    painter.restore();
}
} // namespace Simulation
