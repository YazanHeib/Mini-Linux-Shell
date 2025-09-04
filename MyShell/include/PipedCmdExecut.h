#ifndef MYSHELL_PIPEDCMDEXECUT_H
#define MYSHELL_PIPEDCMDEXECUT_H

#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <sys/wait.h>
#include <iostream>
#include <array>
#include <sstream>
#include <cstring>
# include "Command.h"
#include "MyJobs.h"
#include "CmdExecut.h"

using namespace std;


class PipedCmdExecut {

private:
    // This Vector Will Contain All The Parts Of The Piped Command.
    vector<vector<string>> commands;

    vector<string> currentCMD;


    /**
     * This Method Will Get An Piped Command And Dived It Down Into Short Commands.
     * For Example The Command : cat my_file.txt | grep "Error".
     * Will Be Dived To cat my_file.txt, grep "Error"
     */
    void breakPipedCommand(vector<string> &fullCommand);


    /**
     * At This Method Will Create All The Pipe That Will Contain.
     */
    void CreatePipes(vector<array<int, 2>> &pipes, int commandLen);


    /**
     * At This Method Will Close All The Pipes, That Opened To Handle The Command.
     */
    void closePipes(const vector<array<int, 2>> &pipes, int length);


    /**
     * At This Method Will Create The argv Array Of command, To Run It.
     * @param commands The Full Command With Pipes.
     * @param curr The Current Command Index We Have Reached.
     * @return Argv That Contain Current Command And His Paramters.
     */
    vector<char *> createArgv(const vector<vector<string>>& commands, int curr);


    /**
     * At This Method Will Create A Process By 'Fork()' At The Pipline.
     * And Redirect The Input/Output with 'dup2()' Function According To Our Location In The Command.
     */
    void createProcessAndRun(const vector<array<int, 2>> &pipes, int currCMD, int length, MyJobs &jobs);

public:

    /**
     * At This Method Will Handle And Run Piped Command By Create A Child Process With 'fork()'.
     * @param command The User Command.
     * @param jobs The Jobs We Run In The Terminal.
     */
    void executePipeCmd(Command &command, MyJobs &jobs);

};


#endif //MYSHELL_PIPEDCMDEXECUT_H
