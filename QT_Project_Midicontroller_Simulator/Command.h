#ifndef COMMAND_H
#define COMMAND_H

// Vereiste 4: Overerving - Command is de gemeenschappelijke basisklasse voor alle presetcommando's.
// In mijn project zijn er verschillende presetacties: opslaan, verwijderen, hernoemen en uploaden.
// In plaats van deze acties volledig afzonderlijk op te bouwen, laat ik ze allemaal dezelfde basisklasse gebruiken.

// Vereiste 5: Correct polymorfisme - De verschillende presetcommando's kunnen via dezelfde Command-interface uitgevoerd worden.
// Elk commando geeft zelf invulling aan execute(), waardoor de juiste presetactie wordt uitgevoerd
// zonder dat de aanroepende code de concrete commandoklasse moet kennen.

// Vereiste 7: Basisklasse - Command legt vast welke functionaliteit elk presetcommando moet aanbieden.
// Hierdoor kan ik nieuwe presetacties toevoegen zonder de algemene manier waarop commando's worden aangeroepen te veranderen.

// Vereiste 8: Abstracte basisklasse - Command kan niet rechtstreeks aangemaakt worden.
// Een algemeen Command-object zou namelijk geen concrete presetactie uitvoeren.
// Daarom verplicht ik elke afgeleide klasse om zelf een uitvoering te voorzien.

// Presetcommando's zijn: DeletePresetCommand, SavePresetCommand, RenamePresetCommand en UploadPresetCommand.
class Command
{
public:

    // Virtual destructor
    virtual ~Command() = default;

    // Vereiste 9: Virtuele functie - execute() maakt het mogelijk
    // om via een Command-referentie de juiste afgeleide implementatie uit te voeren.
    // Abstract execution function
    virtual bool execute() = 0;
};

#endif // COMMAND_H