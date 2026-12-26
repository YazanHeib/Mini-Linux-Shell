#ifndef MYSHELL_CMDEXECUT_H
#define MYSHELL_CMDEXECUT_H

#include "Command.h"
#include "MyJobs.h"
#include "MyRedirection.h"
#include <cerrno>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <sys/wait.h>
#include <unistd.h>

using namespace std;

/**
 * Executes external commands outside a pipeline.
 */
class CmdExecut
{

  private:
    /**
     * Resolves an explicit path or searches PATH.
     * @param command Command name or path.
     * @return The executable path, or an empty string if no match is found.
     */
    string findExecutPath(const string &command);

    /**
     * Builds the argument list for execv().
     * @param param Command name and arguments. Keep the strings alive while using
     * argv.
     * @return A null-terminated vector of pointers into param.
     */
    vector<char *> bulidArgv(const vector<string> &param);

    /**
     * Checks whether the command specifies a path.
     * @param command Command name or path.
     * @return True if the command contains a slash.
     */
    bool CheckIfFullPath(const string &command);

    /**
     * Checks execute permission with access().
     * @param path Path to check.
     * @return True if the X_OK check succeeds.
     */
    bool CheckIfIsExecut(const string &path);

    /**
     * Searches PATH in order for the command.
     * @param command Command name to find.
     * @return The first path that passes the execute check, or an empty string.
     */
    string searchInPath(const string &command);

    /**
     * Waits for a foreground process and records its result.
     * @param process PID of the child process.
     * @param jobs Job manager that stores the result.
     */
    void waitForProcess(pid_t process, MyJobs &jobs);

    /**
     * Redirects the background child's standard input to /dev/null before
     * applying explicit redirections.
     */
    void setupBackgroundInput();

    /**
     * Runs the command in the child process.
     * @param command Command with the background flag.
     * @param path Resolved executable path.
     * @param argv Null-terminated argument list for execv().
     * @param redirections Redirection operators and filenames in command order.
     */
    void runChildProcess(const Command &command, const string &path, const vector<char *> &argv,
                         const vector<string> &redirections);

    /**
     * Registers the child and handles foreground or background execution.
     * @param process PID of the child process.
     * @param command Command associated with the job.
     * @param jobs Job manager that tracks the child process.
     */
    void handleParentProcess(pid_t process, const Command &command, MyJobs &jobs);

  public:
    /**
     * Runs a command in a child process and waits only for foreground commands.
     * @param command Command to run, including any redirections.
     * @param jobs Job manager that tracks the child process.
     */
    void execute(Command &command, MyJobs &jobs);

    /**
     * Extracts input and output redirections in command order.
     * @param parameters Command tokens from which complete redirection pairs are
     * removed.
     * @return Operators and filenames, including any trailing operator without a
     * filename.
     */
    vector<string> CheckIfHadRedirct(vector<string> &parameters);
};

#endif // MYSHELL_CMDEXECUT_H