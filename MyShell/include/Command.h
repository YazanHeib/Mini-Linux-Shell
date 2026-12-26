#ifndef MYSHELL_COMMAND_H
#define MYSHELL_COMMAND_H

#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

/**
 * Parses a command line into a command name, tokens, and a background flag.
 */
class Command
{

  private:
    /**
     * True when the command is marked for background execution.
     */
    bool isFinish;
    string command;
    vector<string> parameters;

    /**
     * Reads the first word of the command line.
     * @param command User input to parse.
     * @return The command name, or an empty string if there are no words.
     */
    string getTheCommand(const string &command);

    /**
     * Splits the input on whitespace and removes a trailing background marker.
     * @param command Command line to tokenize.
     */
    void initParametersVector(const string &command);

    /**
     * Extracts the command name and initializes the parameters.
     * @param userCommand Command line entered by the user.
     */
    void splitTheCommand(const string &userCommand);

  public:
    /**
     * Parses the user's command line.
     * @param userCommand Input line, including any arguments and operators.
     */
    Command(const string &userCommand);

    ~Command();

    /**
     * @return True if the command is marked to run in the background.
     */
    bool getIsFinish() const;

    /**
     * Sets the background flag.
     * @param isFinish True for background execution, false for foreground
     * execution.
     */
    void setIsFinish(bool isFinish);

    /**
     * @return The stored command name.
     */
    string getCommand() const;

    /**
     * Changes the command name without reparsing the parameters.
     * @param newCommand New command name.
     */
    void setCommand(const string &newCommand);

    /**
     * @return The command tokens, including the command name but excluding a
     * trailing `&`.
     */
    vector<string> getParameters() const;
};

#endif // MYSHELL_COMMAND_H