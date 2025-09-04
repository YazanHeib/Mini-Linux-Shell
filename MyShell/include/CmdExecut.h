#ifndef MYSHELL_CMDEXECUT_H
#define MYSHELL_CMDEXECUT_H


#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <filesystem>
#include <sstream>
#include <cstdlib>
#include <iostream>
#include "Command.h"
#include "MyJobs.h"
#include "MyRedirection.h"

using namespace std;


/**
 * This Class Handles The Execution Of Shell Commands That Entered By The User.
 */
class CmdExecut {

private:


    /**
     * Find The Full Path Of Command File,
     * For Example '/bin/ls' Will Return The File Of Ls Command
     * @param command
     * @return String That Will Contain Full Path.
     */
    string findExecutPath(const string& command);


    /**
     * At This Method Will Build The Argv Of The Command,
     * For Example 'echo C++' Will Return ["echo","C++"].
     * @param path Command Path.
     * @param param Command And Parameters.
     * @return The Argv Of All The Command And His Parameters.
     */
    vector<char *> bulidArgv(const vector<string> param);


    /**
     * Check If The Command Contain A Full Path.
     * @param command User Command.
     * @return True If The Command Is A Full Path, OtherWise False.
     */
    bool CheckIfFullPath(const string& command);


    /**
     * Check If We Can Run The Command File.
     * @param path
     * @return True If We Can Run The Command File, Otherwise False.
     */
    bool CheckIfIsExecut(const string& path);


    /**
     * Searches For The Executable File Of The Given Command In The System's PATH.
     * @param command
     * @return String That Contain The Full Path, Otherwise Empty String.
     */
    string searchInPath(const string& command);


    /**
     *  At This Method Will Get The Command Vector And Will Check If This Command Contain An Redirect.
     * @param paramters The Command Vector Parameters.
     * @return Vector That Contain The File Name And Redirect Operator.
     */
    vector<string> CheckIfHadRedirct(vector<string>& parameters);


public:

    /**
     * At This Method Will Run The Command By Create A Child Process With 'fork()' Function,
     * And Run The Command In The Child Process.
     * @param command The User Command.
     * @param jobs The Jobs We Run In The Terminal.
     */
    void execute(Command &command, MyJobs &jobs);

};


#endif //MYSHELL_CMDEXECUT_H
