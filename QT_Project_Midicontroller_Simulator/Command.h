#ifndef COMMAND_H
#define COMMAND_H

namespace Presets
{
// Vereiste 4: useful and correct inheritance (explain why)
// Command is de gemeenschappelijke basisklasse voor alle presetcommando's.
// In mijn project zijn er verschillende presetacties: opslaan, verwijderen, hernoemen en uploaden.
// In plaats van deze acties volledig afzonderlijk op te bouwen, laat ik ze allemaal dezelfde basisklasse gebruiken.

// Vereiste 5: useful and correct polymorphism (explain why)
// De verschillende presetcommando's kunnen via dezelfde Command-interface uitgevoerd worden.
// Elk commando geeft zelf invulling aan execute(), waardoor de juiste presetactie wordt uitgevoerd
// zonder dat de aanroepende code de concrete commandoklasse moet kennen.

// Vereiste 7: useful and correct base class
// Command legt vast welke functionaliteit elk presetcommando moet aanbieden.
// Hierdoor kan ik nieuwe presetacties toevoegen zonder de algemene manier waarop commando's worden aangeroepen te veranderen.

// Vereiste 8: useful and correct abstract base class
// Command kan niet rechtstreeks aangemaakt worden.
// Een algemeen Command-object zou namelijk geen concrete presetactie uitvoeren.
// Daarom verplicht ik elke afgeleide klasse om zelf een uitvoering te voorzien.

// Presetcommando's zijn: DeletePresetCommand, SavePresetCommand, RenamePresetCommand en UploadPresetCommand.
class Command
{
public:

    // Virtual destructor
    virtual ~Command() = default;

    // Vereiste 9: useful and correct virtual function
    // execute() maakt het mogelijk
    // om via een Command-referentie de juiste afgeleide implementatie uit te voeren.
    // PresetManagerWidget::runCommand() gebruikt dat: zonder virtual zou daar niet de actie van het echte commando starten.
    // Abstract execution function
    virtual bool execute() = 0;
};
} // namespace Presets

#endif // COMMAND_H