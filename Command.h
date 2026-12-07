#ifndef COMMAND_H
#define COMMAND_H

class Command
{
public:

    // Virtual destructor
    virtual ~Command() = default;

    // Abstract execution function
    virtual bool execute() = 0;
};

#endif // COMMAND_H