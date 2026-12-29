# ABOUT

De MIDI Controller Simulator is een C++-applicatie ontwikkeld met Qt 6. Het project simuleert een fysieke MIDI-controller en biedt een grafische interface waarmee de gebruiker de controller kan configureren, bedienen en visualiseren.

De controller bestaat uit maximaal 8 banken, met elk 8 encoders en bijbehorende drukknoppen. Daarnaast beschikt hij over 8 afzonderlijke knoppen en een multifunctionele knop. De configuratie omvat onder andere MIDI-kanalen, MIDI-noten, Control Change-waarden, LED-kleuren en knopfuncties.

Het project is opgebouwd rond een modulaire objectgeoriënteerde architectuur. De configuratie, hardware-simulatie, grafische interface en het presetbeheer zijn ondergebracht in afzonderlijke klassen met elk hun eigen verantwoordelijkheid.

Configuraties kunnen worden opgeslagen als JSON-presets en opnieuw worden ingeladen. Via het presetbeheer kunnen presets bovendien worden hernoemd, verwijderd en geüpload naar een externe toepassing.

Het doel van dit project is een flexibele en uitbreidbare omgeving te ontwikkelen waarin de werking en configuratie van een MIDI-controller volledig gesimuleerd en beheerd kunnen worden.

# UML

**Vereiste 1: UML diagram of the entire planned project**

Dit klassendiagram toont alle klassen van de simulator, per namespace in een eigen kleur.
Zie [UML.jpeg](UML.jpeg).

# PROJECTSTATUS

De MIDI Controller Simulator is momenteel functioneel. De belangrijkste onderdelen van de applicatie zijn geïmplementeerd.

Op dit moment kan een gebruiker:

- **Controller configureren:** Banken, encoders en knoppen instellen, waaronder namen, MIDI-instellingen, functies en LED-kleuren.
- **Hardware simuleren:** De virtuele MIDI-controller interactief bedienen. Encoders kunnen gedraaid worden en knoppen kunnen ingedrukt worden.
- **Configuratie beheren:** De configuratie wordt centraal bijgehouden en kan via de debugweergave opgevolgd worden.
- **Presets opslaan en beheren:** Configuraties opslaan als JSON-bestanden en bestaande presets hernoemen of verwijderen.
- **Presets uploaden:** Een opgeslagen preset via de voorziene uploadfunctionaliteit doorsturen naar een externe toepassing.

# BUG TICKETS

**Vereiste 54: solve bug ticket (with pull request or commit message issue link and issue branch)**

Bij een encoder heette een veld "MIDI Note Number", maar een encoder stuurt Control Change en geen noten. De gebruiker vulde daar dus eigenlijk het CC-nummer in. Het veld heet nu "CC Number", zowel in de editor als in de debugweergave.

- Bug ticket: [issue #1](https://github.com/QuintenG99/MidicontrollerSimulator/issues/1)
- Branch: [issue-1-cc-nummer](https://github.com/QuintenG99/MidicontrollerSimulator/tree/issue-1-cc-nummer)
- Oplossing: [pull request #2](https://github.com/QuintenG99/MidicontrollerSimulator/pull/2), met `Fixes #1` in de commit zodat het ticket automatisch gesloten werd

Het project compileerde niet op Linux, omdat twee headers met andere hoofdletters geïnclude werden dan de echte bestandsnaam. Windows maakt daar geen verschil tussen, Linux wel. Dit ticket werd gemeld door een medestudent. In 7 bestanden klopt de include nu met de bestandsnaam.

- Bug ticket: [issue #3](https://github.com/QuintenG99/MidicontrollerSimulator/issues/3)
- Branch: [issue-3-include-hoofdletters](https://github.com/QuintenG99/MidicontrollerSimulator/tree/issue-3-include-hoofdletters)
- Oplossing: [pull request #4](https://github.com/QuintenG99/MidicontrollerSimulator/pull/4), met `Fixes #3` in de commit

**Vereiste 55: report a bug ticket on another project**

In Fitness Quest, het project van een medestudent, werd een beschadigd `users.json` overschreven zodra er een nieuw account gemaakt werd. Alle oude accounts en workouts waren dan weg. In het ticket staan de stappen om de bug na te doen, de oorzaak en een voorstel voor de oplossing: het beschadigde bestand eerst een andere naam geven.

- Bug ticket: [issue #3 van C-fitness-quest](https://github.com/TiesBerghs447/C-fitness-quest/issues/3)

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
