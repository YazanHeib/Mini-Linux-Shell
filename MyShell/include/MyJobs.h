#ifndef MYSHELL_MYJOBS_H
#define MYSHELL_MYJOBS_H

#include "Job.h"
#include <cerrno>
#include <iostream>
#include <map>
#include <sys/wait.h>

using namespace std;

/**
 * Tracks shell jobs by process ID.
 */
class MyJobs
{

  private:
    map<pid_t, Job> terimanlJobs;

  public:
    MyJobs();

    ~MyJobs();

    /**
     * Adds a job or replaces the previous entry for the same PID.
     * @param command Job to store.
     */
    void AddNewJob(const Job &command);

    /**
     * Records the process result if the job exists.
     * @param pid Process ID of the job.
     * @param status Raw process status returned through waitpid().
     */
    void setJobResult(pid_t pid, int status);

    /**
     * Reaps finished children and updates their jobs without waiting for running
     * processes.
     */
    void updateJobs();

    /**
     * Updates the jobs and prints each command, PID, and status.
     */
    void printMyJobs();
};

#endif // MYSHELL_MYJOBS_H