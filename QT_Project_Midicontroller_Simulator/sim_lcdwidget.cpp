#include "sim_lcdwidget.h"

#include <QPainter>
#include <QPaintEvent>
#include <QFontDatabase>
#include <QFontMetrics>
#include <QColor>
#include <QSizePolicy>

Sim_LcdWidget::Sim_LcdWidget(Sim_Lcd& lcd, QWidget* parent)
    : QWidget(parent), lcd(lcd)
{
    setMinimumSize(300, 100);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
}

uint16_t Sim_LcdWidget::getID() const
{
    return lcd.getID();
}

void Sim_LcdWidget::refresh()
{
    update();
}

QSize Sim_LcdWidget::sizeHint() const
{
    return QSize(400, 140);
}

void Sim_LcdWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    // LCD achtergrond
    QRectF lcdRect = QRectF(rect()).adjusted(5, 5, -5, -5);

    painter.setPen(QPen(QColor(35, 35, 35), 3));
    painter.setBrush(QColor(90, 110, 75));

    painter.drawRoundedRect(lcdRect, 8, 8);

    // LCD tekstinstellingen
    QFont font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    font.setPointSize(12);
    font.setBold(true);

    painter.setFont(font);
    painter.setPen(QColor(20, 30, 15));

    QFontMetrics metrics(font);

    const int rowCount = lcd.getRowCount();
    const int columnCount = lcd.getColumnCount();

    const qreal leftMargin = 15;
    const qreal topMargin = 12;

    const qreal rowHeight = metrics.height() + 3;

    // Vier tekstregels tekenen
    for (int row = 1; row <= rowCount; row++)
    {
        QString text = QString::fromStdString(lcd.getLine(row));

        // Tekst aanvullen tot 20 tekens
        text = text.left(columnCount);
        text = text.leftJustified(columnCount, ' ');

        qreal y = topMargin + row * rowHeight;

        painter.drawText(
            QPointF(leftMargin, y),
            text
            );
    }
}