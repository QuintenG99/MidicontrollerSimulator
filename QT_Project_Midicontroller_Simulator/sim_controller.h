#ifndef SIM_CONTROLLER_H
#define SIM_CONTROLLER_H

#include <optional>
#include <memory>
#include <vector>
#include <array>
#include <cstdint>

#include "config.h"
#include "idmanager.h"
#include "sim_lcd.h"
#include "sim_bank.h"
#include "sim_button.h"

namespace Simulation
{
// Vereiste 2: useful and correct abstraction (explain why)
// Sim_Controller vormt het centrale aanspreekpunt voor de gesimuleerde MIDI-controller.
// Hierdoor hoeft de rest van de applicatie niet zelf bij te houden welke hardwareonderdelen aanwezig zijn
// of hoe deze worden aangemaakt en beheerd.

// Vereiste 6: useful and correct object composition (explain why)
// Sim_Controller bevat en beheert de Config, Sim_Lcd, Sim_Bank en Sim_Button objecten.
// Zo zitten alle onderdelen van de gesimuleerde controller samen op één plaats en kan ik de volledige controller
// opnieuw opbouwen wanneer de configuratie verandert.
class Sim_Controller
{
private:
    // Configuratie
    Configuration::Config configuration;

    // LCD
    std::optional<Sim_Lcd> lcd;

    // Bankbeheer
    // Vereiste 40: 2 useful and correct smart pointers
    // Bij elke upload worden de oude banken gewist met banks.clear(). unique_ptr geeft dan automatisch hun geheugen vrij.
    // De Sim_Bank zelf verhuist niet als de vector groeit, dus pointers van het scherm naar een bank blijven tot die upload geldig.
    std::vector<std::unique_ptr<Sim_Bank>> banks;
    uint8_t currentBankNumber = 1;

    // Kopie van de banken van voor de laatste Bank Reset, leeg als er niets ongedaan te maken is
    std::vector<std::unique_ptr<Sim_Bank>> savedBanks;

    // Knoppenbeheer
    std::array<std::unique_ptr<Sim_Button>, 9> buttons;

public:
    // Constructor
    explicit Sim_Controller(const Configuration::IDManager& idManager);

    // Configuratie
    void loadConfiguration(
        const Configuration::Config& newConfiguration,
        uint16_t lcdID
        );

    Configuration::Config& getConfiguration();
    const Configuration::Config& getConfiguration() const;

    // Bankbeheer
    void rebuildBanks();

    uint8_t getBankCount() const;
    uint8_t getCurrentBankNumber() const;

    // Geeft false als de bank niet bestaat
    bool changeBank(uint8_t bankNumber);

    // Een Bank Reset ongedaan maken
    void saveBanks();
    void forgetSavedBanks();
    bool restoreBanks();

    Sim_Bank* getBank(uint8_t bankNumber);
    const Sim_Bank* getBank(uint8_t bankNumber) const;

    // LCD-beheer
    Sim_Lcd* getLcd();
    const Sim_Lcd* getLcd() const;

    // Knoppenbeheer
    void rebuildButtons();

    Sim_Button* getButton(uint8_t buttonNumber);
    const Sim_Button* getButton(uint8_t buttonNumber) const;
};
} // namespace Simulation

#endif // SIM_CONTROLLER_H