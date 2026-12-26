#ifndef MYSHELL_JOB_H
#define MYSHELL_JOB_H

#include "Command.h"
#include <iostream>
#include <sys/wait.h>

using namespace std;

/**
 * Tracks a child process, its command, and its termination status.
 */
class Job
{

  private:
    pid_t job_pid;
    Command command;
    bool finishStatus;
    int exitCode;
    int termSignal;

  public:
    /**
     * Creates a job with no recorded result.
     * @param pid Process ID of the child.
     * @param command Command associated with the process.
     */
    Job(pid_t pid, const Command &command);

    ~Job();

    /**
     * @return The process ID of the job.
     */
    pid_t getPid() const;

    /**
     * Sets the process ID.
     * @param pid New process ID.
     */
    void setPid(pid_t pid);

    /**
     * @return A reference to the command stored in this job.
     */
    const Command &getCommand() const;

    /**
     * @return True if the job is marked as finished.
     */
    bool getFinishStatus() const;

    /**
     * Updates the completion flag without changing the recorded result.
     * @param status True if the job has finished.
     */
    void setFinishStatus(bool status);

    /**
     * @return The job status, including the exit code or termination signal when
     * available.
     */
    string getFinshString() const;

    /**
     * Records the exit code or termination signal of a finished process.
     * @param status Raw process status returned through waitpid().
     */
    void setProcessResult(int status);

    /**
     * @return The exit code, or -1 if no normal exit was recorded.
     */
    int getExitCode() const;

    /**
     * @return The termination signal number, or -1 if none was recorded.
     */
    int getTermSignal() const;
};

#endif // MYSHELL_JOB_H