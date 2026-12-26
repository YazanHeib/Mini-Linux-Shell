#include "Job.h"

Job::Job(pid_t pid, const Command &command)
    : job_pid(pid), command(command), finishStatus(false), exitCode(-1), termSignal(-1)
{
}

Job::~Job() = default;

pid_t Job::getPid() const
{
    return job_pid;
}

void Job::setPid(pid_t pid)
{
    job_pid = pid;
}

const Command &Job::getCommand() const
{
    return command;
}

bool Job::getFinishStatus() const
{
    return finishStatus;
}

void Job::setFinishStatus(bool status)
{
    this->finishStatus = status;
}

string Job::getFinshString() const
{
    if (!finishStatus)
        return "In Progress";

    if (termSignal != -1)
        return "Terminated (Signal: " + to_string(termSignal) + ")";

    if (exitCode != -1)
        return "Finished (Exit Code: " + to_string(exitCode) + ")";

    return "Finished (Status Unknown)";
}

void Job::setProcessResult(int status)
{
    // The wait status determines whether to read an exit code or a signal number.
    if (WIFEXITED(status))
    {
        exitCode = WEXITSTATUS(status);
        termSignal = -1;
        finishStatus = true;
    }
    else if (WIFSIGNALED(status))
    {
        termSignal = WTERMSIG(status);
        exitCode = -1;
        finishStatus = true;
    }
}

int Job::getExitCode() const
{
    return exitCode;
}

int Job::getTermSignal() const
{
    return termSignal;
}