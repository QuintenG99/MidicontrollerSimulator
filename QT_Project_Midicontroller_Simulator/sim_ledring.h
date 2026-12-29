#ifndef SIM_LEDRING_H
#define SIM_LEDRING_H

#include <QWidget>
#include <cstdint>

#include "sim_ledmanager.h"

namespace Simulation
{
class Sim_Ledring : public QWidget
{
public:
    // Constructor
    explicit Sim_Ledring(
        uint16_t id,
        Sim_LedManager* ledManager,
        QWidget* parent = nullptr
        );

    // Getters
    uint16_t getID() const;
    Sim_LedManager* getLedManager() const;

    // Weergave bijwerken
    void refresh();

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    uint16_t id;
    Sim_LedManager* ledManager;
};
} // namespace Simulation

#endif // SIM_LEDRING_H