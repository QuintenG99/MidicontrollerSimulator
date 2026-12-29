#include "sim_buttonwidget.h"

#include <QPainter>
#include <QColor>
#include <QPen>
#include <QBrush>
#include <QPaintEvent>
#include <QConicalGradient>
#include <QLineF>

namespace Simulation
{
using namespace Midi;

// Constructor
Sim_ButtonWidget::Sim_ButtonWidget(
    Sim_Button& button,
    QWidget* parent,
    VisualStyle style
    )
    : QWidget(parent),
    button(button),
    visualStyle(style)
{
    if (visualStyle == VisualStyle::Multifunction)
    {
        setMinimumSize(30, 30);
    }
    else
    {
        setMinimumSize(40, 40);
    }

    setSizePolicy(
        QSizePolicy::Preferred,
        QSizePolicy::Preferred
        );

    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
}

// Getter
uint16_t Sim_ButtonWidget::getID() const
{
    return button.getID();
}

// Het grootste vierkant in het midden van de widget
QRectF Sim_ButtonWidget::buttonArea() const
{
    const qreal size = qMin(width(), height()) - 4;

    return QRectF(
        (width() - size) / 2.0,
        (height() - size) / 2.0,
        size,
        size
        );
}

// Bediening met de muis
void Sim_ButtonWidget::mousePressEvent(QMouseEvent* event)
{
    // Alleen een klik binnen de cirkel drukt de knop in
    const qreal distance =
        QLineF(buttonArea().center(), event->position()).length();

    const bool insideButton = distance <= buttonArea().width() / 2.0;

    if (event->button() == Qt::LeftButton && insideButton)
    {
        if (!button.isPressed())
        {
            std::optional<MidiMessage> message = button.press();

            if (message.has_value())
            {
                emit midiMessageCreated(*message);
            }

            emit buttonStateChanged(
                button.getID(),
                button.getState()
                );

            update();
        }

        event->accept();
        return;
    }

    QWidget::mousePressEvent(event);
}

void Sim_ButtonWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        if (button.isPressed())
        {
            std::optional<MidiMessage> message = button.release();

            if (message.has_value())
            {
                emit midiMessageCreated(*message);
            }

            emit buttonStateChanged(
                button.getID(),
                button.getState()
                );

            update();
        }

        event->accept();
        return;
    }

    QWidget::mouseReleaseEvent(event);
}

// Visuele weergave
void Sim_ButtonWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    const QRectF buttonRect = buttonArea();

    QColor buttonColor;
    QColor borderColor;
    qreal borderWidth = 2;

    switch (visualStyle)
    {
    case VisualStyle::Multifunction:

        buttonColor = button.isPressed()
                          ? QColor(150, 25, 25)
                          : QColor(195, 35, 35);

        borderColor = QColor(80, 15, 15);

        break;

    case VisualStyle::Metallic:

        buttonColor = button.isPressed()
                          ? QColor(115, 115, 115)
                          : QColor(190, 190, 190);

        borderColor = QColor(65, 65, 65);

        break;

    case VisualStyle::Standard:

    default:

        buttonColor = button.isPressed()
                          ? QColor(80, 180, 100)
                          : QColor(65, 65, 65);

        borderColor = QColor(30, 30, 30);

        break;
    }

    painter.setPen(
        QPen(borderColor, borderWidth)
        );

    painter.setBrush(buttonColor);

    // Alle knoppen zijn rond
    painter.drawEllipse(buttonRect);

    // Metaalglans
    if (visualStyle == VisualStyle::Metallic)
    {
        // Geborsteld metaal: lichte en donkere delen draaien rond het midden
        QConicalGradient metal(buttonRect.center(), 30);

        const QColor light = buttonColor.lighter(118);
        const QColor dark = buttonColor.darker(135);

        metal.setColorAt(0.00, light);
        metal.setColorAt(0.25, dark);
        metal.setColorAt(0.50, light);
        metal.setColorAt(0.75, dark);
        metal.setColorAt(1.00, light);

        const qreal edge = buttonRect.width() * 0.12;

        painter.setPen(QPen(QColor(120, 118, 112), 1));
        painter.setBrush(metal);

        painter.drawEllipse(buttonRect.adjusted(edge, edge, -edge, -edge));
    }

    // Glans van de multifunctionele knop
    if (visualStyle == VisualStyle::Multifunction)
    {
        const qreal edge = buttonRect.width() * 0.15;

        QRectF highlight = buttonRect.adjusted(
            edge, edge, -edge, -edge
            );

        painter.setPen(Qt::NoPen);

        painter.setBrush(
            QColor(255, 255, 255, 20)
            );

        painter.drawEllipse(highlight);
    }
}
} // namespace Simulation
