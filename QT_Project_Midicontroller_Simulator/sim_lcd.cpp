#include "sim_lcd.h"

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

// LCD control
bool Sim_Lcd::setLine(uint8_t row, const std::string& text)
{
    if (row < 1 || row > ROW_COUNT)
    {
        return false;
    }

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