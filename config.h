#ifndef CONFIG_H
#define CONFIG_H

#include <vector>
#include <array>
#include <cstdint>
#include <string>
#include <optional>

#include "elementtype.h"
#include "idmanager.h"
#include "objectconfig.h"

class Config
{
private:

    // OBJECTCONFIG
    std::array<std::vector<ObjectConfig>, 5> objects;

    // BANK CONFIGURATIE
    uint8_t bankCount = 0;

    // Houdt bij welke encoders actief zijn per bank.
    std::array<std::array<bool, 8>, 8> encoderActive{};

public:

    // INITIALISATIE

    // Initialiseert alle objectconfiguraties.
    Config(const IDManager& idManager);

    // Geeft alle objectconfiguraties van een elementtype terug.
    const std::vector<ObjectConfig>& getObjects(ElementType type) const;


    // Stelt het aantal actieve banken in.
    bool setBankCount(uint8_t bankCount);

    // Geeft het aantal actieve banken terug.
    uint8_t getBankCount() const;

    // Activeert of deactiveert een encoder binnen een bank.
    bool setEncoderActive(uint8_t bankNumber, uint8_t encoderPosition, bool active);

    // Controleert of een encoder actief is binnen een bank.
    bool isEncoderActive(uint8_t bankNumber, uint8_t encoderPosition) const;


    // OBJECTCONFIG AANPASSEN

    // Stelt de naam van een object in.
    bool setObjectName(ElementType type, uint8_t objectNumber, const std::string& name);

    // Geeft de naam van een object terug.
    std::optional<std::string> getObjectName(ElementType type, uint8_t objectNumber) const;

    // Stelt het MIDI Note-nummer van een object in.
    bool setMidiNote(ElementType type, uint8_t objectNumber, uint8_t value);

    // Geeft het MIDI Note-nummer van een object terug.
    std::optional<uint8_t> getMidiNote(ElementType type, uint8_t objectNumber) const;


    // MIDI CC RANGE CONFIGURATIE

    // Stelt de minimale MIDI CC-waarde van een encoder in.
    bool setMinMidiCCValue(uint8_t encoderNumber, uint8_t value);

    // Geeft de minimale MIDI CC-waarde van een encoder terug.
    uint8_t getMinMidiCCValue(uint8_t encoderNumber) const;

    // Stelt de maximale MIDI CC-waarde van een encoder in.
    bool setMaxMidiCCValue(uint8_t encoderNumber, uint8_t value);

    // Geeft de maximale MIDI CC-waarde van een encoder terug.
    uint8_t getMaxMidiCCValue(uint8_t encoderNumber) const;


    // MIDI CHANNEL CONFIGURATIE

    // Stelt het MIDI-kanaal van een object in.
    bool setMidiChannel(ElementType type, uint8_t objectNumber, uint8_t value);

    // Geeft het MIDI-kanaal van een object terug.
    std::optional<uint8_t> getMidiChannel(ElementType type, uint8_t objectNumber) const;

    // BUTTON CONFIGURATIE

    // Stelt de functie van een button in.
    bool setButtonFunction(uint8_t buttonNumber, ButtonFunction function);

    // Geeft de functie van een button terug.
    std::optional<ButtonFunction> getButtonFunction(uint8_t buttonNumber) const;

    // Stelt de modus van een button in.
    bool setButtonMode(uint8_t buttonNumber, ButtonMode mode);

    // Geeft de modus van een button terug.
    std::optional<ButtonMode> getButtonMode(uint8_t buttonNumber) const;

    // Stelt de encoder in die door een button gereset wordt.
    bool setButtonTargetEncoder(uint8_t buttonNumber, uint8_t encoderNumber);

    // Geeft de encoder terug die door een button gereset wordt.
    std::optional<uint8_t> getButtonTargetEncoder(uint8_t buttonNumber) const;

    // Stelt de bank in waarnaar een button schakelt.
    bool setButtonTargetBank(uint8_t buttonNumber, uint8_t bankNumber);

    // Geeft de bank terug waarnaar een button schakelt.
    std::optional<uint8_t> getButtonTargetBank(uint8_t buttonNumber) const;

};

#endif // CONFIG_H



/*
## Functionaliteiten van `Config`

De `Config`-klasse beheert alle configuratiegegevens van je MIDI-controller.

| Functionaliteit | Wat doet het? |
|---|---|
| Initialisatie | Maakt automatisch een `ObjectConfig` aan voor elk object op basis van `IDManager`. |
| Objecten ophalen | Haalt alle objectconfiguraties van een bepaald elementtype op. |
| Objectnaam instellen | Kent een naam toe aan een object. LED-ringen zijn uitgesloten. |
| Objectnaam ophalen | Geeft de naam van een object terug. |
| MIDI Note instellen | Kent een MIDI Note-nummer toe aan een encoder of button. |
| MIDI Note ophalen | Geeft het ingestelde MIDI Note-nummer terug, of `nullopt` als er geen is toegewezen. |
| Minimum MIDI CC instellen | Bepaalt de minimale MIDI CC-waarde van een encoder. |
| Minimum MIDI CC ophalen | Geeft de minimale MIDI CC-waarde van een encoder terug. |
| Maximum MIDI CC instellen | Bepaalt de maximale MIDI CC-waarde van een encoder. |
| Maximum MIDI CC ophalen | Geeft de maximale MIDI CC-waarde van een encoder terug. |

## Standaardwaarden

| Object | Naam | MIDI Note | MIDI CC-bereik |
|---|---|---|---|
| LCD | Leeg | Geen | Niet van toepassing |
| Bank | Leeg | Geen | Niet van toepassing |
| Encoder | Leeg | Geen | 0–127 |
| Button | Leeg | Geen | Niet van toepassing |
| LED-ring | `nullopt` | Geen | Niet van toepassing |

## Validatie

De klasse controleert bij het aanpassen van gegevens:
- Of het elementtype geldig is.
- Of het objectnummer bestaat.
- Of de MIDI Note tussen 0 en 127 ligt.
- Of de MIDI CC-waarde tussen 0 en 127 ligt.
- Of de minimumwaarde niet groter is dan de maximumwaarde.
- Of het objecttype de gevraagde functionaliteit ondersteunt.

**Kort samengevat:** `Config` is de centrale opslag- en beheersklasse voor de instellingen van alle objecten van je MIDI-controller.
*/