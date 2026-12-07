#include "mainwindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "MidicontrollerSimulator_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }
    MainWindow w;
    w.show();
    return QApplication::exec();
}

/*
 *
 * 1. Config — centrale configuratie
Config is het centrale aanspreekpunt tussen de GUI en de configuratiegegevens.

Wat doet Config?
1. Ontvangt de instellingen van de gebruiker via de GUI.
2. Gebruikt IDManager om de juiste ID's toe te kennen.
3. Gebruikt ElementType om de verschillende soorten hardware te identificeren.
4. Maakt de nodige configuratieobjecten aan.
5. Beheert de volledige configuratie.
Config bevat dus:
- BankConfig-objecten.
- ButtonConfig-objecten.
De EncoderConfig-objecten zitten binnen BankConfig.
2. BankConfig — configuratie van een bank
Config maakt een BankConfig aan wanneer er een bank wordt aangemaakt.

BankConfig bevat:
- Bank ID.
- Banknaam.
- Actieve encoders.
- Bankkleur.
- Acht EncoderConfig-objecten.
BankConfig beheert dus zijn eigen encoderconfiguraties.
3. EncoderConfig — configuratie van een encoder
EncoderConfig wordt aangemaakt door BankConfig.

Bevat:
- Encoder ID.
- Encodernaam.
- MIDI Channel.
- MIDI Note.
- MIDI CC Minimum en Maximum.
- Individuele LED-kleur.
- Encoderknopconfiguratie.
En wat met Color?
Je vroeg of EncoderConfig aan Color gekoppeld moet worden.

Mijn voorstel: Color is gewoon een datatype dat EncoderConfig en BankConfig gebruiken.

Bijvoorbeeld:
Color ledColor;

Je hoeft dus geen aparte relatie tussen Config en Color te maken.

Zowel BankConfig als EncoderConfig kunnen Color gebruiken.
- BankConfig bewaart de standaardkleur van de bank.
- EncoderConfig bewaart eventueel een individuele kleur.
De encoder gebruikt zijn individuele kleur als die ingesteld is, anders de bankkleur.
4. ButtonConfig
Deze klasse wordt rechtstreeks beheerd door Config.

Bevat:
- Button ID.
- Naam.
- Actief/inactief.
- MIDI Note.
- ButtonFunction.
- ButtonMode.
- Target Bank.
- Resetconfiguratie.
Hier gebruiken we dus de bestaande enums ButtonFunction en ButtonMode.
5. Preset — configuratie bewaren
Hier zou ik jouw voorstel volgen.

Een Preset haalt de volledige configuratie op uit Config en verzamelt die in één geheel.



 *
 * 1. Config
Beheert de volledige configuratie.
- Houdt alle banken bij.
- Houdt alle algemene knoppen bij.
- Ontvangt wijzigingen vanuit de GUI.
- Geeft configuratiegegevens terug aan de GUI.
2. BankConfig
Beheert één bank.
- Bank ID
- Banknaam
- Actieve encoders
- Bank LED-kleur
- Acht EncoderConfig-objecten
3. EncoderConfig
Beheert één encoder binnen een bepaalde bank.
- Encoder ID
- Encodernaam
- MIDI Channel
- MIDI Note
- MIDI CC Minimum en Maximum
- Individuele LED-kleur
- Encoderknopconfiguratie
4. ButtonConfig
Beheert één algemene knop.
- Button ID
- Naam
- Actief/inactief
- MIDI Note
- Button Function
- Button Mode
- Target Bank

//Klasse//                  //Verantwoordelijkheid//
Config                      Houdt de volledige actuele configuratie bij
Preset                      Vertegenwoordigt één opgeslagen configuratie
PresetManager               Beheert alle presets en laadt/bewaart ze
Controller                  Ontvangt de geselecteerde configuratie en verdeelt ze
Simulation                  Bevat de gesimuleerde hardwareobjecten
Encoder, Button, Bank       Gebruiken hun eigen configuratie
*/