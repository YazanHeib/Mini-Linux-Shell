#include "MyJobs.h"


//C'tor That Will Init A New Map.
MyJobs::MyJobs()  {
}


// D'tor.
MyJobs::~MyJobs() = default;


// Add A New Job To The Job Map Method.
void MyJobs::AddNewJob(const Job &command)
{
    terimanlJobs.insert(make_pair(command.getPid(), command));
}


// Print To The Terminal Method.
void MyJobs::printMyJobs()
{
    cout << endl;
    for (const auto& job : terimanlJobs)
    {
        cout << "Job: " << job.second.getCommand().getCommand() << ", Pid: " << job.first << ", Status: " << job.second.getFinshString() << endl;
    }
}


