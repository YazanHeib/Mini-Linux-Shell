#ifndef MYSHELL_JOB_H
#define MYSHELL_JOB_H


#include <iostream>
#include "Command.h"

using namespace std;


/**
 * This Class Will Describe A Job In The Terminal.
 */
class Job {

private:
    pid_t job_pid;
    Command command;
    bool finishStatus;


public:


    /**
     * Default Constructor For MyHistory.
     * @param pid
     * @param command
     * Initializes The 'pid' And The 'user Command'.
     */
    Job(pid_t pid, const Command &command);


    /**
     * Destructor.
     */
    ~Job();


    /**
    * Getter Of  Field 'pid_t'
    * @return pid_t, Return The Command Pid.
    */
    pid_t getPid() const;


    /**
     * Setter Of The Field 'pid_t'.
     * @param pid.
     */
    void setPid(pid_t pid);


    /**
     * Getter Of  Field 'command'.
     * @return const Command&, Return The User Command.
     */
    const Command &getCommand() const;


    /**
     * Getter Of The Field 'status'.
     */
    bool getFinishStatus() const;


    /**
     * Setter OF The Field 'status'.
     */
    void setFinishStatus(bool status);


    /**
     * This Method Will Return 'Done' Or 'In Progress' By The Status.
     */
    string getFinshString() const;

};


#endif //MYSHELL_JOB_H
