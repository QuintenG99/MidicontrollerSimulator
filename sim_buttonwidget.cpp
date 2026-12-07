#include "sim_buttonwidget.h"

#include <QPainter>
#include <QColor>
#include <QPen>
#include <QBrush>
#include <QPaintEvent>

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
        setMinimumSize(75, 75);
        setMaximumSize(90, 90);
    }
    else
    {
        setMinimumSize(55, 55);
        setMaximumSize(75, 75);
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

// Mouse interaction
void Sim_ButtonWidget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        bool changed = button.setState(
            Sim_ButtonState::PRESSED
            );

        if (changed)
        {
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
        bool changed = button.setState(
            Sim_ButtonState::RELEASED
            );

        if (changed)
        {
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

// Visual representation
void Sim_ButtonWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    QRectF buttonRect = rect().adjusted(
        7, 7, -7, -7
        );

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

    // All buttons are circular
    painter.drawEllipse(buttonRect);

    // Metallic highlight
    if (visualStyle == VisualStyle::Metallic)
    {
        QRectF highlight = buttonRect.adjusted(
            7, 7, -7, -7
            );

        painter.setPen(Qt::NoPen);

        painter.setBrush(
            QColor(255, 255, 255, 45)
            );

        painter.drawEllipse(highlight);
    }

    // Multifunction button highlight
    if (visualStyle == VisualStyle::Multifunction)
    {
        QRectF highlight = buttonRect.adjusted(
            12, 12, -12, -12
            );

        painter.setPen(Qt::NoPen);

        painter.setBrush(
            QColor(255, 255, 255, 20)
            );

        painter.drawEllipse(highlight);
    }
}