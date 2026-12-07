#ifndef SIM_BUTTONWIDGET_H
#define SIM_BUTTONWIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <cstdint>

#include "sim_button.h"

class Sim_ButtonWidget : public QWidget
{
    Q_OBJECT

public:
    // Constructor
    explicit Sim_ButtonWidget(
        Sim_Button& button,
        QWidget* parent = nullptr
        );

    // Getters
    uint16_t getID() const;

protected:
    // Mouse interaction
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

    // Visual representation
    void paintEvent(QPaintEvent* event) override;

signals:
    // Button interaction notification
    void buttonStateChanged(
        uint16_t id,
        Sim_ButtonState state
        );

private:
    Sim_Button& button;
};

#endif // SIM_BUTTONWIDGET_H