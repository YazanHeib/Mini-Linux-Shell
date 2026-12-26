#include "CmdExecut.h"
#include <fcntl.h>

bool CmdExecut::CheckIfFullPath(const std::string &command)
{
    return command.find('/') != string::npos;
}

bool CmdExecut::CheckIfIsExecut(const std::string &path)
{
    return access(path.c_str(), X_OK) == 0;
}

string CmdExecut::searchInPath(const string &command)
{
    const char *pathEnv = getenv("PATH");

    if (!pathEnv)
    {
        return "";
    }

    istringstream iss(pathEnv);
    string path;

    while (getline(iss, path, ':'))
    {
        filesystem::path full = path;
        full /= command;

        if (CheckIfIsExecut(full.string()))
        {
            return full.string();
        }
    }
    if ((string(pathEnv).empty() || string(pathEnv).back() == ':') && CheckIfIsExecut(command))
    {
        return command;
    }
    return "";
}

vector<char *> CmdExecut::bulidArgv(const vector<string> &param)
{
    vector<char *> argv;

    // argv pointers remain valid while the original strings are alive.
    for (const auto &parameter : param)
    {
        argv.push_back(const_cast<char *>(parameter.c_str()));
    }
    argv.push_back(nullptr);
    return argv;
}

string CmdExecut::findExecutPath(const string &command)
{
    if (command.empty())
        return "";

    // A slash makes the path explicit, even if it is relative. Skip PATH lookup.
    if (CheckIfFullPath(command))
    {
        return CheckIfIsExecut(command) ? command : "";
    }

    return searchInPath(command);
}

void CmdExecut::setupBackgroundInput()
{
    int nullFd = open("/dev/null", O_RDONLY);
    if (nullFd == -1)
    {
        perror("open /dev/null");
        _exit(EXIT_FAILURE);
    }

    // If stdin was closed, open() may have reused its descriptor.
    if (nullFd == STDIN_FILENO)
        return;

    if (dup2(nullFd, STDIN_FILENO) == -1)
    {
        perror("dup2 /dev/null");
        close(nullFd);
        _exit(EXIT_FAILURE);
    }

    if (close(nullFd) == -1)
    {
        perror("close /dev/null");
        _exit(EXIT_FAILURE);
    }
}

void CmdExecut::execute(Command &command, MyJobs &jobs)
{
    string cmd = command.getCommand();
    vector<string> params = command.getParameters();

    vector<string> redirections = CheckIfHadRedirct(params);

    string path = findExecutPath(cmd);
    if (path.empty())
    {
        cout << "Command not found: " << cmd << endl;
        return;
    }

    // Build argv after removing redirections so erasing tokens cannot invalidate its pointers.
    vector<char *> argv = bulidArgv(params);

    pid_t process = fork();

    if (process == 0)
    {
        runChildProcess(command, path, argv, redirections);
    }
    else if (process > 0)
    {
        handleParentProcess(process, command, jobs);
    }
    else
    {
        cout << "\nError : Fork Failed" << endl;
    }
}

void CmdExecut::runChildProcess(const Command &command, const string &path,
                                const vector<char *> &argv, const vector<string> &redirections)
{
    // Apply explicit input redirection after background setup so it can override /dev/null.
    if (command.getIsFinish())
    {
        setupBackgroundInput();
    }

    MyRedirection redirection;

    if (!redirections.empty() && !redirection.readRedirect(redirections))
    {
        _exit(EXIT_FAILURE);
    }

    execv(path.c_str(), argv.data());

    perror("execv failed");
    _exit(126);
}

void CmdExecut::handleParentProcess(pid_t process, const Command &command, MyJobs &jobs)
{
    Job job(process, command);
    jobs.AddNewJob(job);

    if (command.getIsFinish())
    {
        cout << "\nProcess " << process << " Is Running In Background..." << endl;
    }
    else
    {
        waitForProcess(process, jobs);
    }
}

void CmdExecut::waitForProcess(pid_t process, MyJobs &jobs)
{
    int status;
    pid_t result;

    // Retry waitpid() if a signal interrupts the wait.
    do
    {
        result = waitpid(process, &status, 0);
    } while (result == -1 && errno == EINTR);

    if (result == process)
    {
        jobs.setJobResult(process, status);
    }
    else if (result == -1)
    {
        perror("waitpid failed");
    }
}

vector<string> CmdExecut::CheckIfHadRedirct(vector<string> &params)
{
    vector<string> redirectionsParams;

    for (auto it = params.begin(); it != params.end();)
    {
        if (*it == ">" || *it == "<")
        {
            if ((it + 1) != params.end())
            {
                redirectionsParams.push_back(*it);
                redirectionsParams.push_back(*(it + 1));

                it = params.erase(it, it + 2);
            }
            else
            {
                // Keep the trailing operator so readRedirect() can report the missing
                // filename.
                redirectionsParams.push_back(*it);
                break;
            }
        }
        else
        {
            it++;
        }
    }
    return redirectionsParams;
}