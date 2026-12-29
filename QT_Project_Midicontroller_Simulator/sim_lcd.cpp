#include "sim_lcd.h"

namespace Simulation
{
// Constructor
Sim_Lcd::Sim_Lcd(uint16_t id)
    : id(id)
{
    clear();
}

// Getters
uint16_t Sim_Lcd::getID() const
{
    return id;
}

uint8_t Sim_Lcd::getRowCount() const
{
    return ROW_COUNT;
}

uint8_t Sim_Lcd::getColumnCount() const
{
    return COLUMN_COUNT;
}

const std::string& Sim_Lcd::getLine(uint8_t row) const
{
    return lines.at(row - 1);
}

// Bediening van de LCD
bool Sim_Lcd::setLine(uint8_t row, const std::string& text)
{
    if (row < 1 || row > ROW_COUNT)
    {
        return false;
    }

    // Vereiste 44: useful string class usage (c++ functionality)
    // Een LCD-regel heeft plaats voor 20 tekens. substr() knipt een langere tekst af, zoals een lange banknaam,
    // en geeft een kortere tekst gewoon volledig terug. Met een char-array moest die lengtecontrole zelf geschreven worden.
    lines[row - 1] = text.substr(0, COLUMN_COUNT);

    return true;
}

bool Sim_Lcd::clearLine(uint8_t row)
{
    if (row < 1 || row > ROW_COUNT)
    {
        return false;
    }

    lines[row - 1].clear();

    return true;
}

void Sim_Lcd::clear()
{
    for (std::string& line : lines)
    {
        line.clear();
    }
}
} // namespace Simulation
