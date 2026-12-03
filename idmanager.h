#ifndef IDMANAGER_H
#define IDMANAGER_H

#include <cstdint>
#include "elementtype.h"

class IDManager
{
private:
    // Maximum capacity per element category
    static constexpr uint8_t MAX_LCD       = 1;
    static constexpr uint8_t MAX_LEDRINGS  = 8;
    static constexpr uint8_t MAX_BANKS     = 8;
    static constexpr uint8_t MAX_ENCODERS  = 64;
    static constexpr uint8_t MAX_BUTTONS   = 73;

    //als er een invalid ID is wordt category + 1111111 meegegeven aan de klass
    static constexpr uint8_t INVALID_OBJECT_ID = 127;

    // Fixed hardware mapping
    uint16_t encoderLedRingMap[8];

public:
    IDManager();

    //returns maximum capacity of an element category
    uint8_t getMaxCapacity(ElementType type) const;

    //Generates a unique ID for an element/
    uint16_t getID(ElementType type, uint8_t objectNumber) const;

    // Geeft de LED-ring terug die aan een encoder gekoppeld is.
    uint8_t getLedringForEncoder(uint8_t encoderNumber) const;

    // Geeft de encoder terug die aan een button gekoppeld is.
    uint8_t getEncoderForButton(uint8_t buttonNumber) const;
};

#endif



/*
    De gebruiker selecteert encoder 4 in de GUI.
    EncoderConfig voert setObject(4) uit.
    EncoderConfig vraagt aan IDManager om de ID te genereren.
    IDManager combineert de categorie en het objectnummer.
    IDManager retourneert de ID.
    EncoderConfig bewaart de ID.





















// # FUNCTIONALITEIT

/*
Exact. Je `IDManager` wordt eigenlijk de **centrale inventaris en identificatiedienst van je volledige controller**. Andere klassen kunnen hem raadplegen om te weten welke fysieke elementen bestaan, welke ID ze hebben en welke beperkingen er gelden.

Ik zou de functionaliteit als volgt afbakenen.

# 1. Verantwoordelijkheden van IDManager

### A. Inventarisbeheer
De `IDManager` kent de beschikbare hardware-elementen en hun maximale aantallen.

| Element | Maximaal aantal |
|---|---:|
| LCD | 1 |
| LEDRing | 8 |
| Bank | 8 |
| Encoder | 8 |
| Button | 17 |

Hij kan bijvoorbeeld controleren of er nog een encoder beschikbaar is.

### B. ID-generatie en registratie

De `IDManager` kent elk fysiek of logisch element een unieke ID toe.

Je gebruikt hiervoor een systeem van 10 bits:

- Eerste 3 bits: categorie.
- Laatste 7 bits: objectnummer.

| Categorie | Eerste 3 bits |
|---|---|
| LCD | `000` |
| LEDRing | `001` |
| Bank | `010` |
| Encoder | `011` |
| Button | `100` |

De overige 7 bits geven het objectnummer weer (0–127).

**Voorbeeld:**

Je voorbeeld `001000011` bestaat uit slechts 9 bits. De correcte 10-bitnotatie voor LEDRing 3 is:

```text
001 0000011
│   │
│   └── Objectnummer 3
└────── LEDRing
```

Dus:

```text
0010000011
```

Je slaat dit in C++ op als een `uint16_t`, niet als een string met binaire cijfers.

### C. ID-validatie

Andere klassen kunnen vragen stellen aan de `IDManager`.

Bijvoorbeeld:

- Bestaat deze ID?
- Is dit een geldige encoder-ID?
- Bestaat dit objectnummer?
- Is deze ID al toegekend?
- Valt deze ID binnen de beschikbare capaciteit?

De `Preset` kan bijvoorbeeld controleren of een configuratie alleen bestaande hardware-elementen gebruikt.

### D. Hardwaremapping

Een belangrijke functie in jouw project is het koppelen van LED-ringen aan encoders.

Bijvoorbeeld:

| Encoder ID | LEDRing ID |
|---|---|
| 385 | 129 |
| 386 | 130 |
| 387 | 131 |
| 388 | 132 |

Die koppeling blijft vast, ongeacht welke bank actief is.

De `IDManager` bewaart dus de fysieke hardwaremapping.

---

# 2. Welke functies zou IDManager krijgen?

Ik zou beginnen met deze functies:

| Functie | Verantwoordelijkheid |
|---|---|
| `generateID()` | Genereert een ID op basis van categorie en nummer. |
| `isValid()` | Controleert of een ID geldig is. |
| `getCategory()` | Haalt de categorie uit een ID. |
| `getObjectNumber()` | Haalt het objectnummer uit een ID. |
| `isAvailable()` | Controleert of een objectnummer beschikbaar is. |
| `getMaxCapacity()` | Geeft de maximale capaciteit per categorie terug. |
| `registerElement()` | Registreert een element. |
| `getLedRingID()` | Zoekt de LED-ring die bij een encoder hoort. |

Je hoeft niet noodzakelijk al deze functies meteen te implementeren.

# 3. Wat mag IDManager NIET doen?

Dit is belangrijk voor je architectuur.

De `IDManager` is een inventaris, geen objectmanager.

Hij mag dus niet:

- Encoders aanmaken.
- Buttons aanmaken.
- Banken aanmaken.
- Presets beheren.
- MIDI-configuraties beheren.
- Bankconfiguraties beheren.

Hij houdt enkel bij welke elementen bestaan en hoe ze geïdentificeerd worden.

# 4. Hoe communiceren andere klassen ermee?

Bijvoorbeeld:

```text
             IDManager
          (Inventaris / ID-register)
                  |
       ┌──────────┼──────────┐
       |          |          |
     Preset    Controller  BankConfig
       |          |          |
       └──── raadpleegt ─────┘
```

De `Preset` vraagt bijvoorbeeld aan `IDManager` of encoder-ID `385` geldig is.

De `Controller` kan de inventaris raadplegen om te bepalen welke fysieke elementen beschikbaar zijn.

Dit is een **dependency-relatie** in UML wanneer de klassen de IDManager gebruiken zonder hem zelf als langdurig lidobject te bewaren.

---

## 5. Mijn voorstel voor de uiteindelijke klasse

Ik zou je `IDManager` onderverdelen in vijf verantwoordelijkheden:

1. **Inventory:** maximale aantallen en beschikbare elementen.
2. **ID Generation:** ID's samenstellen volgens het 10-bitprotocol.
3. **ID Registry:** toegekende ID's registreren.
4. **Validation:** controleren of ID's geldig en beschikbaar zijn.
5. **Hardware Mapping:** vaste koppeling tussen fysieke encoders en LED-ringen.

Zo wordt `IDManager` effectief de technische bijbel van je controller: andere klassen hoeven de interne regels van je identificatiesysteem niet te kennen. Ze hoeven alleen de juiste informatie op te vragen.
*/