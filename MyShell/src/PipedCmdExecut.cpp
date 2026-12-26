#include "PipedCmdExecut.h"

void PipedCmdExecut::breakPipedCommand(vector<std::string> &fullCommand)
{
    commands.clear();
    currentCMD.clear();

    for (const string &cmdPart : fullCommand)
    {
        if (cmdPart != "|")
        {
            currentCMD.push_back(cmdPart);
        }
        else if (!saveCurrentCommand())
        {
            commands.clear();
            return;
        }
    }

    // The last stage has no following pipe to trigger the usual check.
    if (!saveCurrentCommand())
    {
        commands.clear();
    }
}

bool PipedCmdExecut::saveCurrentCommand()
{
    if (currentCMD.empty())
    {
        cout << "Error: Illegal Syntax, Please Try Again." << endl;
        return false;
    }

    commands.push_back(currentCMD);
    currentCMD.clear();
    return true;
}

bool PipedCmdExecut::CreatePipes(vector<array<int, 2>> &pipes, int commandLen)
{
    pipes.resize(commandLen - 1);

    for (int i = 0; i < commandLen - 1; i++)
    {
        if (pipe(pipes[i].data()) == -1)
        {
            cout << "Error: Couldn't Create The Pipe, Please Try Again." << endl;
            // Only the pipes created before this failure have valid descriptors.
            for (int j = 0; j < i; j++)
            {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }

            pipes.clear();
            return false;
        }
    }
    return true;
}

void PipedCmdExecut::closePipes(const vector<array<int, 2>> &pipes, int length)
{
    for (int i = 0; i < length - 1; i++)
    {
        close(pipes[i][0]);

        close(pipes[i][1]);
    }
}

vector<char *> PipedCmdExecut::createArgv(const vector<vector<std::string>> &commands, int currCMD)
{
    vector<char *> argv;

    for (const string &currPosCmd : commands[currCMD])
    {
        argv.push_back(const_cast<char *>(currPosCmd.c_str()));
    }

    argv.push_back(nullptr);
    return argv;
}

pid_t PipedCmdExecut::createProcessAndRun(const vector<array<int, 2>> &pipes, int curr, int length,
                                          MyJobs &jobs)
{
    pid_t process = fork();

    if (process > 0)
    {
        Job newJob(process, Command(commands[curr][0]));
        jobs.AddNewJob(newJob);
    }
    else if (process < 0)
    {
        cout << "Error: Couldn't Create The Process, Please Try Again." << endl;
        return -1;
    }

    if (process == 0)
    {
        // Connect the pipes first so file redirections can override them.
        setupChildPipes(pipes, curr, length);

        CmdExecut cmdExecut;
        MyRedirection redirection;

        vector<string> redirections = cmdExecut.CheckIfHadRedirct(commands[curr]);

        if (!redirections.empty() && !redirection.readRedirect(redirections))
        {
            _exit(EXIT_FAILURE);
        }

        vector<char *> argv = createArgv(commands, curr);

        execvp(argv[0], argv.data());

        perror("execvp failed");
        _exit(126);
    }
    return process;
}

void PipedCmdExecut::setupChildPipes(const vector<array<int, 2>> &pipes, int curr, int length)
{
    // Each stage reads from the previous pipe and writes to the next, where present.
    if (curr > 0)
    {
        if (dup2(pipes[curr - 1][0], STDIN_FILENO) == -1)
        {
            cerr << "Error: Failed To Redirect Pipe Input." << endl;
            closePipes(pipes, length);
            _exit(EXIT_FAILURE);
        }
    }
    if (curr < length - 1)
    {
        if (dup2(pipes[curr][1], STDOUT_FILENO) == -1)
        {
            cerr << "Error: Failed To Redirect Pipe Output." << endl;
            closePipes(pipes, length);
            _exit(EXIT_FAILURE);
        }
    }

    // Close inherited pipe ends so only the intended readers and writers keep them open.
    closePipes(pipes, length);
}

void PipedCmdExecut::executePipeCmd(Command &command, MyJobs &jobs)
{
    vector<string> cmd = command.getParameters();
    breakPipedCommand(cmd);

    if (commands.empty())
    {
        return;
    }

    int commandLen = commands.size();
    vector<array<int, 2>> pipes;
    if (!CreatePipes(pipes, commandLen))
    {
        return;
    }

    vector<pid_t> childPids;
    bool forkFailed = false;

    // Start all stages before waiting so a full pipe cannot block the pipeline at startup.
    for (int i = 0; i < commandLen; ++i)
    {
        pid_t pid = createProcessAndRun(pipes, i, commandLen, jobs);

        if (pid < 0)
        {
            forkFailed = true;
            break;
        }
        childPids.push_back(pid);
    }

    // Close the parent's copies so readers see EOF when the last writer closes its end.
    for (const auto &pipe : pipes)
    {
        close(pipe[0]);
        close(pipe[1]);
    }

    if (forkFailed)
    {
        for (pid_t pid : childPids)
        {
            kill(pid, SIGTERM);
        }
    }
    if (forkFailed || !command.getIsFinish())
    {
        waitForProcesses(childPids, jobs);
    }
}

void PipedCmdExecut::waitForProcesses(const vector<pid_t> &childPids, MyJobs &jobs)
{
    // Wait by PID so a background job cannot be mistaken for a pipeline child.
    for (pid_t pid : childPids)
    {
        int status;
        pid_t result;

        do
        {
            result = waitpid(pid, &status, 0);
        } while (result == -1 && errno == EINTR);

        if (result == pid)
        {
            jobs.setJobResult(pid, status);
        }
        else if (result == -1)
        {
            perror("waitpid failed");
        }
    }
}