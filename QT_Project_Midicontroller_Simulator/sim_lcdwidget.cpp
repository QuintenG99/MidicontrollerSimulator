#include "sim_lcdwidget.h"

#include <QPainter>
#include <QPaintEvent>
#include <QFontDatabase>
#include <QFontMetrics>
#include <QColor>
#include <QSizePolicy>

namespace Simulation
{
Sim_LcdWidget::Sim_LcdWidget(Sim_Lcd& lcd, QWidget* parent)
    : QWidget(parent), lcd(lcd)
{
    setMinimumSize(200, 80);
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

    // Zwarte behuizing met vier schroeven
    const QRectF housing = QRectF(rect()).adjusted(12, 3, -12, -3);

    painter.setPen(QPen(QColor(70, 70, 70), 1));
    painter.setBrush(QColor(165, 165, 165));

    for (qreal x : {5.0, width() - 5.0})
    {
        for (qreal y : {8.0, height() - 8.0})
        {
            painter.drawEllipse(QPointF(x, y), 3, 3);
        }
    }

    painter.setPen(QPen(QColor(50, 50, 50), 1));
    painter.setBrush(QColor(24, 24, 24));
    painter.drawRect(housing);

    // Blauw scherm
    const QRectF screen = housing.adjusted(
        housing.width() * 0.04,
        housing.height() * 0.10,
        -housing.width() * 0.04,
        -housing.height() * 0.10
        );

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(28, 62, 150));
    painter.drawRect(screen);

    // Tekst: elke regel krijgt een vierde van het scherm
    const int rowCount = lcd.getRowCount();
    const int columnCount = lcd.getColumnCount();

    const QRectF textArea = screen.adjusted(4, 2, -4, -2);
    const qreal rowHeight = textArea.height() / rowCount;

    QFont font = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    font.setBold(true);
    font.setPixelSize(100);

    // Kies de grootste letter waarbij alle kolommen en regels passen
    const QFontMetricsF metrics(font);

    const qreal scale = qMin(
        textArea.width() / (metrics.horizontalAdvance('M') * columnCount),
        rowHeight / metrics.height()
        );

    font.setPixelSize(qMax(1, static_cast<int>(100 * scale)));

    painter.setFont(font);
    painter.setPen(QColor(235, 242, 255));

    for (int row = 1; row <= rowCount; row++)
    {
        const QString text =
            QString::fromStdString(lcd.getLine(row)).left(columnCount);

        painter.drawText(
            QRectF(
                textArea.left(),
                textArea.top() + (row - 1) * rowHeight,
                textArea.width(),
                rowHeight
                ),
            Qt::AlignLeft | Qt::AlignVCenter,
            text
            );
    }
}
} // namespace Simulation
