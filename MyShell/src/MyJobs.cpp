#include "MyJobs.h"

MyJobs::MyJobs()
{
}

MyJobs::~MyJobs() = default;

void MyJobs::AddNewJob(const Job &command)
{
    // The system may reuse the PID of a finished job.
    terimanlJobs.insert_or_assign(command.getPid(), command);
}

void MyJobs::setJobResult(pid_t pid, int status)
{
    auto it = terimanlJobs.find(pid);

    if (it != terimanlJobs.end())
    {
        it->second.setProcessResult(status);
    }
}

void MyJobs::updateJobs()
{
    for (auto &[pid, job] : terimanlJobs)
    {
        if (job.getFinishStatus())
            continue;

        int status = 0;
        pid_t result;

        do
        {
            result = waitpid(pid, &status, WNOHANG);
        } while (result == -1 && errno == EINTR);

        // With WNOHANG, a zero result leaves the job in progress.
        if (result == pid)
        {
            job.setProcessResult(status);
        }
        else if (result == -1 && errno == ECHILD)
        {
            // There is no waitable child with this PID, so no status is available.
            job.setFinishStatus(true);
        }
    }
}

void MyJobs::printMyJobs()
{
    updateJobs();
    cout << endl;

    for (auto &[pid, job] : terimanlJobs)
    {
        cout << "Job: " << job.getCommand().getCommand() << ", Pid: " << pid
             << ", Status: " << job.getFinshString() << endl;
    }
}