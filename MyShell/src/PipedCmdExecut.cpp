#include "PipedCmdExecut.h"


// Dived The Command Into The Pipe Part Method.
void PipedCmdExecut::breakPipedCommand(vector<std::string> &fullCommand)
{
    // Clear The Part Command Vector, And The Full Vector If The Contain Any Commands.
    commands.clear();
    currentCMD.clear();

    for (const string& cmdPart : fullCommand)
    {
        if (cmdPart != "|")
        {
            // If We Don't Get The Pipe Will Push The Command Into Vector.
            currentCMD.push_back(cmdPart);
        }
        // Otherwise We Had Get An Pipe Symbol In The Command.
        else
        {
            if (!currentCMD.empty())
            {
                // Push The Command Into The Vector That Will Coronation All The Command Parts.
                commands.push_back(currentCMD);
                currentCMD.clear();
            }
            // OtherWise We Had Get Into Situation That We Have An Pipe Without Command After.
            else
            {
                // Print Error Message And Exit.
                cout << "Error: Illegal Syntax, Please Try Again." << endl;
                return;
            }
        }
    }

    // Add The Last Command To The Vector.
    if (! currentCMD.empty())
    {
        commands.push_back(currentCMD);
        currentCMD.clear();
    }
    // Otherwise We Don't Have Last Command, Will Print An Error Message And Exit.
    else
    {
        cout << "Error: Illegal Syntax, Please Try Again." << endl;
        return;
    }
}


// The Method That Will Create The Pipes Of The Command.
void PipedCmdExecut::CreatePipes(vector<array<int, 2>>& pipes, int commandLen)
{
    // Create Pipes To Connect Adjacent Commands In The Pipeline.
    pipes.resize(commandLen - 1);

    // For Each Two Command Will Create A Pipe.
    for (int i = 0; i < commandLen - 1; i++)
    {
        // Create A Pipe And Save His Output And Input End To Pipe[i].
        if (pipe(pipes[i].data()) == -1)
        {
            cout << "Error: Couldn't Create The Pipe, Please Try Again." << endl;
            return;
        }
    }
}


// At This Method Will Close Read And Write Pipes.
void PipedCmdExecut::closePipes(const vector<array<int, 2>>& pipes, int length)
{
    for (int i = 0; i < length - 1; i++)
    {
        // Close The Read End Of Pipe.
        close(pipes[i][0]);

        // Close The Write End Of The Pipe.
        close(pipes[i][1]);
    }
}


// Bulid The Command Argv Method.
vector<char*> PipedCmdExecut::createArgv(const vector<vector<std::string>>& commands, int currCMD)
{
    vector<char*> argv;

    // Create the argv For The Current Command Position.
    for (const string& currPosCmd : commands[currCMD])
    {
        argv.push_back(const_cast<char*>(currPosCmd.c_str()));
    }

    // Push A 'nullptr' In Such To Execuate it.
    argv.push_back(nullptr);
    return argv;
}


// At This Method Will Create A Process For Specified Piped Command And Run It.
void PipedCmdExecut::createProcessAndRun(const vector<array<int, 2>>& pipes, int curr, int length, MyJobs &jobs)
{
    // Create A Child Process With 'fork()' Function.
    pid_t process = fork();

    // Create A New Jon With The Job pid And Add It To The Job Vector.
    Job job(process, Command(commands[curr][0]));
    jobs.AddNewJob(job);

    if (process == 0)
    {
        // If Is Not The First Command, Redirect The Input From Previous Pipe.
        if (curr > 0)
        {
            dup2(pipes[curr - 1][0], STDIN_FILENO);
        }
        // Redirect Output If We Don't In The last Command.
        if (curr < length - 1)
        {
            dup2(pipes[curr][1], STDOUT_FILENO);
        }

        // Close All The Pipes.
        closePipes(pipes, length);

        // Create The Argv Of The Current Command.
        vector<char*> argv = createArgv(commands, curr);

        // Execute The Command Using 'execvp' Function.
        execvp(argv[0], argv.data());


        // If We Failed Will Print An Error Message And Exit.
        cout << "Error: execv failed" << endl;
        exit(-1);
    }
}


// Piped Command Execute Method.
void PipedCmdExecut::executePipeCmd(Command &command, MyJobs &jobs)
{
    // Get The Command And Dived To Small Command That Pipe Command Is
    vector<string> cmd = command.getParameters();
    breakPipedCommand(cmd);

    // Check If The Command Is Empty, Will Return.
    if (commands.empty())
    {
        return;
    }

    // Create A Pipes Between The Sub-Commands.
    int commandLen = commands.size();
    vector<array<int, 2>> pipes;
    CreatePipes(pipes, commandLen);


    // For Each Sub-Command Create An Child Prosses And Set Up Redirection.
    for (int i = 0; i < commandLen; ++i)
    {
        createProcessAndRun(pipes, i, commandLen, jobs);
    }

    // Close All Pips That Open.
    for (const auto& pipe : pipes)
    {
        close(pipe[0]);
        close(pipe[1]);
    }

    // Wait For All The Child Process To Finish.
    for (int i = 0; i < commandLen; ++i)
    {
        wait(nullptr);
    }
}