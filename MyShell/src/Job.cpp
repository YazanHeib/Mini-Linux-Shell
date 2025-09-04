#include "Job.h"

// C'tor.
Job::Job(pid_t pid, const Command &command) : job_pid(pid), command(command), finishStatus(false) {}


// D'tor
Job::~Job() = default;


// 'pid_t' Getter.
pid_t Job::getPid() const { return job_pid; }


// 'pid_t' Setter.
void Job::setPid(pid_t pid) { job_pid = pid; }


// 'Command' Getter.
const Command &Job::getCommand() const { return command; }


// 'status' Getter.
bool Job::getFinishStatus()  const { return finishStatus; }


// 'status' Setter.
void Job::setFinishStatus(bool status) { this->finishStatus = status; }


// Return Is Finsh.
string Job::getFinshString() const
{
    return finishStatus ? "In Progress" : "Finished";
}