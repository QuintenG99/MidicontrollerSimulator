#include "sim_buttonwidget.h"

#include <QPainter>
#include <QColor>
#include <QPaintEvent>

// Constructor
Sim_ButtonWidget::Sim_ButtonWidget(
    Sim_Button& button,
    QWidget* parent
    )
    : QWidget(parent),
    button(button)
{
    setMinimumSize(60, 60);
    setMaximumSize(120, 120);

    setSizePolicy(
        QSizePolicy::Preferred,
        QSizePolicy::Preferred
        );

    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
}

// Getters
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

    QRectF buttonRect = rect().adjusted(5, 5, -5, -5);

    QColor buttonColor;

    if (button.isPressed())
    {
        buttonColor = QColor(80, 180, 100);
    }
    else
    {
        buttonColor = QColor(65, 65, 65);
    }

    painter.setBrush(buttonColor);
    painter.setPen(QPen(QColor(30, 30, 30), 2));

    painter.drawRoundedRect(
        buttonRect,
        8,
        8
        );
}