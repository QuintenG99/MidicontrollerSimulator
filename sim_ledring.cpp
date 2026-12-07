#include "sim_ledring.h"

#include <QPainter>
#include <QPaintEvent>
#include <QColor>
#include <QPointF>
#include <QtMath>

#include <stdexcept>

// Constructor
Sim_Ledring::Sim_Ledring(
    uint16_t id,
    Sim_LedManager* ledManager,
    QWidget* parent
    )
    : QWidget(parent),
    id(id),
    ledManager(ledManager)
{
    if (ledManager == nullptr)
    {
        throw std::invalid_argument(
            "Sim_Ledring requires a valid Sim_LedManager"
            );
    }

    setMinimumSize(180, 180);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
}

// Getters
uint16_t Sim_Ledring::getID() const
{
    return id;
}

Sim_LedManager* Sim_Ledring::getLedManager() const
{
    return ledManager;
}

// Visual update
void Sim_Ledring::refresh()
{
    update();
}

// Paint event
void Sim_Ledring::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    if (ledManager == nullptr)
    {
        return;
    }

    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    const int ledCount = ledManager->getLedCount();

    const QPointF center(
        width() / 2.0,
        height() / 2.0
        );

    const qreal radius = qMin(width(), height()) * 0.35;
    const qreal ledRadius = qMin(width(), height()) * 0.045;

    for (int i = 0; i < ledCount; i++)
    {
        const Sim_Led* led = ledManager->getLed(i + 1);

        if (led == nullptr)
        {
            continue;
        }

        // Calculate LED position
        const qreal angle =
            qDegreesToRadians(-90.0 + (360.0 / ledCount) * i);

        const QPointF position(
            center.x() + radius * qCos(angle),
            center.y() + radius * qSin(angle)
            );

        // Determine LED color
        QColor ledColor;

        if (led->isActive())
        {
            const Color color = led->getColor();

            ledColor = QColor(
                color.red,
                color.green,
                color.blue
                );
        }
        else
        {
            ledColor = QColor(45, 45, 45);
        }

        // Draw LED
        painter.setPen(Qt::NoPen);
        painter.setBrush(ledColor);

        painter.drawEllipse(
            position,
            ledRadius,
            ledRadius
            );
    }
}