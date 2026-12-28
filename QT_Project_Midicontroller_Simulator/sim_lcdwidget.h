#ifndef SIM_LCDWIDGET_H
#define SIM_LCDWIDGET_H

#include <QWidget>

#include "sim_lcd.h"

namespace Simulation
{
class Sim_LcdWidget : public QWidget
{
public:
    explicit Sim_LcdWidget(Sim_Lcd& lcd, QWidget* parent = nullptr);

    uint16_t getID() const;

    void refresh();

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    Sim_Lcd& lcd;
};
} // namespace Simulation

#endif // SIM_LCDWIDGET_H