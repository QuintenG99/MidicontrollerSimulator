#ifndef SIM_LCD_H
#define SIM_LCD_H

#include <cstdint>
#include <string>
#include <array>

namespace Simulation
{
class Sim_Lcd
{
private:
    static constexpr uint8_t ROW_COUNT = 4;
    static constexpr uint8_t COLUMN_COUNT = 20;

    uint16_t id;

    std::array<std::string, ROW_COUNT> lines;

public:
    // Constructor
    explicit Sim_Lcd(uint16_t id);

    // Getters
    uint16_t getID() const;
    uint8_t getRowCount() const;
    uint8_t getColumnCount() const;

    const std::string& getLine(uint8_t row) const;

    // Bediening van de LCD
    // Vereiste 39: at least 4 useful const references for functions
    // De tekst wordt alleen gelezen, dus de string hoeft niet gekopieerd te worden bij het doorgeven.
    // Door const& mag je ook rechtstreeks een tijdelijke tekst meegeven.
    bool setLine(uint8_t row, const std::string& text);
    bool clearLine(uint8_t row);
    void clear();
};
} // namespace Simulation

#endif // SIM_LCD_H