# # ABOUT

De MIDI Controller Simulator is een C++-applicatie ontwikkeld met Qt 6. Het project simuleert een fysieke MIDI-controller en biedt een grafische interface waarmee de gebruiker de controller kan configureren, bedienen en visualiseren.

De controller bestaat uit maximaal 8 banken, met elk 8 encoders en bijbehorende drukknoppen. Daarnaast beschikt hij over 8 afzonderlijke knoppen en een multifunctionele knop. De configuratie omvat onder andere MIDI-kanalen, MIDI-noten, Control Change-waarden, LED-kleuren en knopfuncties.

Het project is opgebouwd rond een modulaire objectgeoriënteerde architectuur. De configuratie, hardware-simulatie, grafische interface en het presetbeheer zijn ondergebracht in afzonderlijke klassen met elk hun eigen verantwoordelijkheid.

Configuraties kunnen worden opgeslagen als JSON-presets en opnieuw worden ingeladen. Via het presetbeheer kunnen presets bovendien worden hernoemd, verwijderd en geüpload naar een externe toepassing.

Het doel van dit project is een flexibele en uitbreidbare omgeving te ontwikkelen waarin de werking en configuratie van een MIDI-controller volledig gesimuleerd en beheerd kunnen worden.

# UML
Hieronder kan je de UML van mijn midicontroller simulator terug vinden. 
![[UML.jpeg]]

# PROJECTSTATUS

De MIDI Controller Simulator is momenteel functioneel. De belangrijkste onderdelen van de applicatie zijn geïmplementeerd.

Op dit moment kan een gebruiker:

- **Controller configureren:** Banken, encoders en knoppen instellen, waaronder namen, MIDI-instellingen, functies en LED-kleuren.
    
- **Hardware simuleren:** De virtuele MIDI-controller interactief bedienen. Encoders kunnen gedraaid worden en knoppen kunnen ingedrukt worden.
    
- **Configuratie beheren:** De configuratie wordt centraal bijgehouden en kan via de debugweergave opgevolgd worden.
    
- **Presets opslaan en beheren:** Configuraties opslaan als JSON-bestanden en bestaande presets hernoemen of verwijderen.
    
- **Presets uploaden:** Een opgeslagen preset via de voorziene uploadfunctionaliteit doorsturen naar een externe toepassing.

# WORKING BUILD MANUAL

## Requirements

Om het project lokaal te kunnen compileren en uitvoeren, zijn de volgende tools nodig:

- **C++17-compatible compiler**
    
- **CMake 3.19 of hoger**
    
- **Qt 6.5 of hoger**
    
- **Qt Creator** (aanbevolen als ontwikkelomgeving)
    
- **Git** (om de repository te downloaden)
    

## Build Instructions

1. Clone de repository naar je lokale computer.
    
2. Open het project in Qt Creator door het `CMakeLists.txt`-bestand te selecteren.
    
3. Selecteer een geschikte Qt 6.5+ kit en configureer het CMake-project.
    
4. Laat Qt Creator het project compileren.
    
5. Start de applicatie via Qt Creator.
    

## Running the Application

Na een succesvolle build kan de MIDI Controller Simulator rechtstreeks vanuit Qt Creator gestart worden.

De applicatie opent vervolgens de hoofdinterface, waarin de gebruiker de controller kan configureren, simuleren en presets kan beheren.