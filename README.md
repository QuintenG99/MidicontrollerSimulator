# ABOUT

De MIDI Controller Simulator is een C++-applicatie ontwikkeld met Qt 6. Het project simuleert een fysieke MIDI-controller en biedt een grafische interface waarmee de gebruiker de controller kan configureren, bedienen en visualiseren.

De controller bestaat uit maximaal 8 banken, met elk 8 encoders en bijbehorende drukknoppen. Daarnaast beschikt hij over 8 afzonderlijke knoppen en een multifunctionele knop. De configuratie omvat onder andere MIDI-kanalen, MIDI-noten, Control Change-waarden, LED-kleuren en knopfuncties.

Het project is opgebouwd rond een modulaire objectgeoriënteerde architectuur. De configuratie, hardware-simulatie, grafische interface en het presetbeheer zijn ondergebracht in afzonderlijke klassen met elk hun eigen verantwoordelijkheid.

Configuraties kunnen worden opgeslagen als JSON-presets en opnieuw worden ingeladen. Via het presetbeheer kunnen presets bovendien worden hernoemd, verwijderd en geüpload naar de simulator.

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
- **Presets uploaden:** Een opgeslagen preset naar de simulator in hetzelfde programma sturen. De simulator neemt dan de instellingen van die preset over.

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

**Vereiste 20: working build manual as readme on GitHub (project must be possible to build from scratch on a clean PC)**

Deze stappen vertrekken van een Windows-pc waar nog niets op geïnstalleerd is. Volg ze in deze volgorde. Voor een Mac staan de verschillen onder [Bouwen op macOS](#bouwen-op-macos).

## 1. Programma's installeren

1. **Git**: download en installeer via [git-scm.com](https://git-scm.com/downloads). De standaardinstellingen zijn goed.
2. **Qt**: download de [Qt Online Installer](https://www.qt.io/download-qt-installer-oss) en maak een gratis Qt-account. Kies bij het installeren voor **Custom Installation** en vink dit aan:
   - bij **Qt**, onder een versie **6.7 of hoger** (getest met 6.11.2): **MinGW 64-bit**
   - bij **Build Tools** (in oudere installers *Developer and Designer Tools*): **MinGW 64-bit**, **CMake** en **Ninja**
   - **Qt Creator**

Extra Qt-modules of andere libraries zijn niet nodig. De C++17-compiler zit bij MinGW.

## 2. Project downloaden

Open een terminal in de map waar het project moet komen:

```
git clone https://github.com/QuintenG99/MidicontrollerSimulator.git
```

## 3. Bouwen en starten met Qt Creator

1. Open Qt Creator en kies **File > Open File or Project**.
2. Selecteer `MidicontrollerSimulator/QT_Project_Midicontroller_Simulator/CMakeLists.txt`.
3. Vink de kit **Desktop Qt 6.x MinGW 64-bit** aan en klik op **Configure Project**.
4. Kies linksonder bij het computericoon **MidicontrollerSimulator** als programma om te starten. De namen met `tst_` zijn de unit tests.
5. Bouw het project met **Ctrl+B**.
6. Start het programma met **Ctrl+R**.

Het hoofdvenster opent met links de configuratie, in het midden de simulator en rechts de MIDI-monitor.

## 4. Controleren of het werkt

1. Kies links bij het aantal banken **1**, activeer een encoder en geef hem een **CC Number**, bijvoorbeeld 20.
2. Klik op **Save Preset** en geef de preset een naam.
3. Selecteer de preset in de lijst en klik op **Upload**. De simulator neemt de instellingen pas over na een upload.
4. Sleep met de muis over de encoder. In het tabblad **Monitor** verschijnen de MIDI-berichten.

## Bouwen zonder Qt Creator

Dit kan ook in de opdrachtprompt (cmd), vanuit de map `MidicontrollerSimulator`. Pas `6.11.2` en `mingw1310_64` aan als er andere versies in `C:\Qt` staan.

```
set PATH=C:\Qt\6.11.2\mingw_64\bin;C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;%PATH%
cmake -S QT_Project_Midicontroller_Simulator -B build -G Ninja -DCMAKE_PREFIX_PATH=C:/Qt/6.11.2/mingw_64
cmake --build build
ctest --test-dir build
build\MidicontrollerSimulator.exe
```

`ctest` voert de unit tests uit. Op Linux wordt het project bij elke push automatisch gebouwd en getest, zie [linux.yml](.github/workflows/linux.yml).

## Bouwen op macOS

1. Installeer **Xcode** uit de App Store en open het één keer, zodat het zijn onderdelen kan installeren. Daar zit de C++-compiler in. Git zit er ook bij.
2. Installeer **Qt** zoals in stap 1 hierboven, maar vink onder de Qt-versie **macOS** aan in plaats van MinGW 64-bit. De MinGW-compiler is niet nodig, **CMake**, **Ninja** en **Qt Creator** wel.
3. Volg daarna stap 2, 3 en 4 hierboven. Kies in Qt Creator de kit **Desktop Qt 6.x for macOS** en gebruik **Cmd** in plaats van **Ctrl**.

Zonder Qt Creator kan het in de Terminal, vanuit de map `MidicontrollerSimulator`. Pas `6.11.2` aan als er een andere versie in `~/Qt` staat.

```
export PATH="$HOME/Qt/Tools/CMake/CMake.app/Contents/bin:$HOME/Qt/Tools/Ninja:$PATH"
cmake -S QT_Project_Midicontroller_Simulator -B build -G Ninja -DCMAKE_PREFIX_PATH="$HOME/Qt/6.11.2/macos"
cmake --build build
ctest --test-dir build
./build/MidicontrollerSimulator.app/Contents/MacOS/MidicontrollerSimulator
```

Start het programma met die laatste regel of via Qt Creator, niet door te dubbelklikken in Finder. De map `Presets` wordt gemaakt in de map van waaruit het programma start, en vanuit Finder is dat een map waarin niet geschreven mag worden.

## Problemen oplossen

- **Geen kit te zien in Qt Creator**: MinGW 64-bit (Windows) of macOS (Mac) ontbreekt. Start de **MaintenanceTool** in de map waar Qt staat en voeg het toe.
- **"Could not find a configuration file for package Qt6"**: de gekozen Qt-versie is te oud. Installeer versie 6.7 of hoger.
- **"not in executable format" bij het starten**: het bouwen werd onderbroken. Stop de debugger en kies **Build > Rebuild**.
