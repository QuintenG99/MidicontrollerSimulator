#ifndef COMMAND_H
#define COMMAND_H

// Vereiste 4: Overerving - Command vormt de gemeenschappelijke basisklasse voor alle presetcommando's.
// Vereiste 7: Basisklasse - Command definieert de gemeenschappelijke interface die alle afgeleide presetcommando's moeten implementeren.
// Vereiste 8: Abstracte basisklasse - Door de pure virtual functie execute() kan Command niet rechtstreeks geïnstantieerd worden.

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