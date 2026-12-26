#ifndef MYSHELL_MYHISTORY_H
#define MYSHELL_MYHISTORY_H

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

/**
 * Manages the command history for the current shell session.
 */
class MyHistory
{

  private:
    vector<string> terminalHistory;
    const string fileName;

  public:
    /**
     * Sets the history file path to history.txt in the initial working directory.
     */
    MyHistory();

    ~MyHistory();

    /**
     * Adds an entry to the session history.
     * @param userCommand Command name supplied by the shell.
     */
    void addCommand(const string &userCommand);

    /**
     * Prints the numbered command names in the order they were entered.
     */
    void printHistory();

    /**
     * Appends the session history to history.txt.
     */
    void writeToFile();
};

#endif // MYSHELL_MYHISTORY_H