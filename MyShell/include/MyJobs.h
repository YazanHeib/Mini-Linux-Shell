#ifndef MYSHELL_MYJOBS_H
#define MYSHELL_MYJOBS_H


#include <iostream>
#include <map>
#include "Job.h"

using namespace std;


/**
 * At This Class Will Manage The Jobs W'll Create To Run The User Commands.
 */
class MyJobs {

private:

    map<pid_t, Job> terimanlJobs;


public:

    /**
     * Default Constructor For Init MyJobs.
     */
    MyJobs();


    /**
     * Destructor.
     */
    ~MyJobs();


    /**
     * Add A New Job To The Job's Map.
     * @param pid
     * @param command
     */
    void AddNewJob(const Job &command);


    /**
     * Print All The Jobs To The Terminal.
     */
    void printMyJobs();


};


#endif //MYSHELL_MYJOBS_H
