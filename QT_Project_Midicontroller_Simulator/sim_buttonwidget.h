#ifndef SIM_BUTTONWIDGET_H
#define SIM_BUTTONWIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <cstdint>

#include "sim_button.h"

namespace Simulation
{
class Sim_ButtonWidget : public QWidget
{
    Q_OBJECT

public:

    enum class VisualStyle
    {
        Standard,
        Multifunction,
        Metallic
    };

    explicit Sim_ButtonWidget(
        Sim_Button& button,
        QWidget* parent = nullptr,
        VisualStyle style = VisualStyle::Standard
        );

    uint16_t getID() const;

protected:

    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void paintEvent(QPaintEvent* event) override;

signals:

    void buttonStateChanged(
        uint16_t id,
        Sim_ButtonState state
        );

    void midiMessageCreated(const Midi::MidiMessage& message);

private:

    Sim_Button& button;
    VisualStyle visualStyle;

    // The square around the round button
    QRectF buttonArea() const;
};
} // namespace Simulation

#endif // SIM_BUTTONWIDGET_H