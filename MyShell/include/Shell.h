#ifndef MYSHELL_SHELL_H
#define MYSHELL_SHELL_H


#include <unistd.h>
#include <sys/wait.h>
#include <filesystem>
#include <sstream>
#include <algorithm>
#include <climits>
#include <unistd.h>
#include <iostream>
#include "MyHistory.h"
#include "MyJobs.h"
#include "CmdExecut.h"
#include "PipedCmdExecut.h"

using namespace std;


/**
 * In This Class, We Will Implement The Terminal And Manage All User Input.
 */
class Shell {

private:

    MyHistory *history;
    MyJobs *jobs;
    CmdExecut *cmdExecut;
    PipedCmdExecut* pipedCmdExecut;
    string input;


    /**
     * Print The Welcome Message When The Program Run.
     */
    void printHelloMessage();


    /**
     * Print The Exit Message When The User Exit Terminal
     */
    void printExitMessage();


    /**
     * At This Method Will Return The Current Location In File Hierarchy.
     */
     char* getLocation();

public:


    /**
     * Default Constructor.
     */
    Shell();


    /**
     * Default Destructor.
     */
    ~Shell();


    /**
     * Run The Terminal And Manaege The User Input.
     */
    void run();

};


#endif //MYSHELL_SHELL_H
