#ifndef MYSHELL_SHELL_H
#define MYSHELL_SHELL_H

#include "CmdExecut.h"
#include "MyHistory.h"
#include "MyJobs.h"
#include "PipedCmdExecut.h"
#include <algorithm>
#include <climits>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <sys/wait.h>
#include <unistd.h>

using namespace std;

/**
 * Manages user input, command execution, jobs, and command history.
 */
class Shell
{

  private:
    MyHistory *history;
    MyJobs *jobs;
    CmdExecut *cmdExecut;
    PipedCmdExecut *pipedCmdExecut;
    string input;

    /**
     * Prints the shell welcome message.
     */
    void printHelloMessage();

    /**
     * Prints the shell exit message.
     */
    void printExitMessage();

    /**
     * @return The current working directory, or "Unknown" if getcwd() fails.
     */
    string getLocation();

  public:
    /**
     * Constructs a new shell instance.
     */
    Shell();

    /**
     * Destroys the shell instance and cleans up resources.
     */
    ~Shell();

    /**
     * Reads and runs commands until exit or end of input, then saves the session
     * history.
     */
    void run();
};

#endif // MYSHELL_SHELL_H