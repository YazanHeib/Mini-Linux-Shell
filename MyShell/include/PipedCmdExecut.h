#ifndef MYSHELL_PIPEDCMDEXECUT_H
#define MYSHELL_PIPEDCMDEXECUT_H

#include "CmdExecut.h"
#include "Command.h"
#include "MyJobs.h"
#include <array>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

using namespace std;

/**
 * Runs commands in a pipeline with one child process per command.
 */
class PipedCmdExecut
{

  private:
    /**
     * Command tokens grouped by pipeline stage.
     */
    vector<vector<string>> commands;

    /**
     * Tokens collected for the current stage.
     */
    vector<string> currentCMD;

    /**
     * Splits a pipeline into commands and discards the result if a stage is
     * empty.
     * @param fullCommand Command tokens including pipe operators.
     */
    void breakPipedCommand(vector<string> &fullCommand);

    /**
     * Saves the current command and clears its tokens for the next stage.
     * @return True if the command was saved, false if it was empty.
     */
    bool saveCurrentCommand();

    /**
     * Creates a pipe between each pair of adjacent commands.
     * @param pipes Read and write descriptors for each pipe. Cleared on failure.
     * @param commandLen Number of commands in the pipeline.
     * @return True if all pipes were created.
     */
    bool CreatePipes(vector<array<int, 2>> &pipes, int commandLen);

    /**
     * Closes both ends of each pipe in the current process.
     * @param pipes Pipe descriptors to close.
     * @param length Number of commands in the pipeline.
     */
    void closePipes(const vector<array<int, 2>> &pipes, int length);

    /**
     * Builds the argument list for execvp().
     * @param commands Command tokens grouped by pipeline stage.
     * @param curr Index of the current command.
     * @return A null-terminated vector of pointers into the selected command's
     * strings.
     */
    vector<char *> createArgv(const vector<vector<string>> &commands, int curr);

    /**
     * Forks a child, connects its pipes, applies redirections, and runs the
     * command.
     * @param pipes Pipe descriptors for the pipeline.
     * @param currCMD Index of the command to run.
     * @param length Number of commands in the pipeline.
     * @param jobs Job manager that tracks the child process.
     * @return The child PID in the parent, or -1 if fork() fails.
     */
    pid_t createProcessAndRun(const vector<array<int, 2>> &pipes, int currCMD, int length,
                              MyJobs &jobs);

    /**
     * Connects the child to adjacent pipes and closes the original pipe
     * descriptors.
     * @param pipes Pipe descriptors inherited by the child.
     * @param curr Index of the current command.
     * @param length Number of commands in the pipeline.
     */
    void setupChildPipes(const vector<array<int, 2>> &pipes, int curr, int length);

    /**
     * Waits for each child and records its result.
     * @param childPids Process IDs of the pipeline children.
     * @param jobs Job manager that stores the results.
     */
    void waitForProcesses(const vector<pid_t> &childPids, MyJobs &jobs);

  public:
    /**
     * Runs a pipeline in the foreground or background. If fork() fails, sends
     * SIGTERM to the children already started and waits for them.
     * @param command Pipeline entered by the user.
     * @param jobs Job manager that tracks each pipeline stage.
     */
    void executePipeCmd(Command &command, MyJobs &jobs);
};

#endif // MYSHELL_PIPEDCMDEXECUT_H