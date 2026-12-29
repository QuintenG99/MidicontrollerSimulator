#include "sim_ledring.h"

#include <QPainter>
#include <QPaintEvent>
#include <QColor>
#include <QPointF>
#include <QtMath>

#include <stdexcept>

namespace Simulation
{
using namespace Configuration;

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

    setMinimumSize(60, 60);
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

// Weergave bijwerken
void Sim_Ledring::refresh()
{
    update();
}

// Tekenen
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

    const qreal size = qMin(width(), height());
    const qreal radius = size * 0.41;
    const qreal ledSize = size * 0.085;

    // Teken de vier schroeven van de ledring
    painter.setPen(QPen(QColor(70, 70, 70), 1));
    painter.setBrush(QColor(165, 165, 165));

    for (int i = 0; i < 4; ++i)
    {
        const qreal angle = qDegreesToRadians(45.0 + 90.0 * i);

        painter.drawEllipse(
            QPointF(
                center.x() + size * 0.46 * qCos(angle),
                center.y() + size * 0.46 * qSin(angle)
                ),
            size * 0.022,
            size * 0.022
            );
    }

    for (int i = 0; i < ledCount; i++)
    {
        const Sim_Led* led = ledManager->getLed(i + 1);

        if (led == nullptr)
        {
            continue;
        }

        // Bereken de plaats van de led
        const qreal degrees = -90.0 + (360.0 / ledCount) * i;
        const qreal angle = qDegreesToRadians(degrees);

        const QPointF position(
            center.x() + radius * qCos(angle),
            center.y() + radius * qSin(angle)
            );

        // Bepaal de kleur van de led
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
            ledColor = QColor(120, 112, 100);
        }

        // Teken de led: een witte vierkante behuizing met het licht erin
        painter.save();

        painter.translate(position);
        painter.rotate(degrees);

        painter.setPen(Qt::NoPen);

        if (led->isActive())
        {
            QColor glow = ledColor;
            glow.setAlpha(70);

            painter.setBrush(glow);
            painter.drawEllipse(QPointF(0, 0), ledSize, ledSize);
        }

        painter.setBrush(led->isActive() ? ledColor : QColor(205, 198, 186));
        painter.drawRect(QRectF(-ledSize / 2, -ledSize / 2, ledSize, ledSize));

        painter.setBrush(led->isActive() ? ledColor.lighter(150) : ledColor);
        painter.drawEllipse(QPointF(0, 0), ledSize * 0.36, ledSize * 0.36);

        painter.restore();
    }
}
} // namespace Simulation
