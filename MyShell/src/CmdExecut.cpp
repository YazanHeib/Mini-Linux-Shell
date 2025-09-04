#include "CmdExecut.h"



// This Method Will Check If The Command Contain A Full Path.
bool CmdExecut::CheckIfFullPath(const std::string &command)
{
    return command[0] == '/' || command.find("./") == 0;
}


// At This Method Will Check If We Can Run The Command File.
bool CmdExecut::CheckIfIsExecut(const std::string &path)
{
    return access(path.c_str(), X_OK) == 0;
}


// Searches For The Executable File Of The Given Command In The System's PATH.
string CmdExecut::searchInPath(const string &command)
{
    const char * pathEnv = getenv("PATH");

    // Return Empty String If The Path Non Set's.
    if (! pathEnv){
        return "";
    }

    // Create A Stream To Read The Path.
    istringstream iss(pathEnv);
    string path;

    while (getline(iss, path, ':'))
    {
        // We Will Start Current Folder, And Add The Command Name To Path.
        filesystem::path full = path;
        full /= command;

        if (CheckIfIsExecut(full.string()))
        {
            // Return The Full Path.
            return full.string();
        }
    }
    return "";
}


// Build Argv Method.
vector<char*> CmdExecut::bulidArgv(const vector<string> param)
{
    // init a Vector Of The Argv, and Push The Path To First Index.
    vector<char*> argv;

    // Push The Command And The Parameters To Argv.
    for (const auto & parameter : param)
    {
        argv.push_back(const_cast<char *>(parameter.c_str()));
    }
    // Push 'nullptr' At The End Of Argv In Such To Send It 'execv'.
    argv.push_back(nullptr);
    return argv;
}


string CmdExecut::findExecutPath(const string &command)
{
    if (command.empty())
        return "";

    // Will Check If Path Is Full, For Example '/bin/cd'.
    if (CheckIfFullPath(command) && CheckIfIsExecut(command)) {
        return command;
    }

    // Search According To Path.
    return searchInPath(command);
}


// At This Method Will Run The Command By Create A Child Process, And Add The New Job To Job Vector.
void CmdExecut::execute(Command &command, MyJobs &jobs)
{

    // Getting The Command Parameters And The Command From The User.
    string cmd = command.getCommand();
    vector<string> params = command.getParameters();

    // Check If The Command Has Redirect.
    vector<string> redirections = CheckIfHadRedirct(params);

    // Getting The Path Of The File.
    string path = findExecutPath(cmd);
    if (path.empty())
    {
        cout << "Command not found: " << cmd << endl;
        return;
    }


    // Bulid The Argv Of The Command.
    vector<char *> argv = bulidArgv( params);


    // Create A Child Process, And Job And Send It The Jobs Vector.
    pid_t process = fork();

    if (process == 0)
    {
        MyRedirection redirection;

        // if The Redirection Vector Is Not Empty Will Redirect Output/Input Based By The User Command.
        if (!redirections.empty())
        {
            redirection.readRedirect(redirections);
        }

        // We Are In The Child Process.
        execv(path.c_str(), argv.data());

        cout << "Error : execv failed" << endl;
        exit(-1);
    }

    else if (process > 0)
    {
        // Just If Fork Succeeded.
        Job job(process, command);
        jobs.AddNewJob(job);

        if (command.getIsFinish())
        {
            cout << "\nProcess " << process << " Is Running In Background..." << endl;
        }
        // If The Command Is Marked As Background, Don't Wait For The Child Process.
        else
        {
            // Parent Process.
            int status;
            waitpid(process, &status, 0);
        }
    }

    // If The Process Create Failed, 'fork()' function.
    else
    {
        cout << "\nError : Fork Failed" << endl;
    }
}


// At This Method Will Search Redirect In The Command.
vector<string> CmdExecut::CheckIfHadRedirct(vector<string>& params)
{
    // Init An Vector For The Redirect Operator And The File Name.
    vector<string> redirectionsParams;

    // For Each Part Of The Command.
    for (auto it = params.begin(); it != params.end();)
    {
        if (*it == ">" || *it == "<")
        {
            if ((it + 1) != params.end())
            {
                // Push The Input/Output Redirection Operators, And The File Name To The Vector.
                redirectionsParams.push_back(*it);
                redirectionsParams.push_back(*(it + 1));

                // Delete The Input/Output Redirection Operators, And The File Name From The Original Vector.
                it = params.erase(it, it + 2);
            }
            // In Otherwise The User Had Give A Redirection Operator Without File Name.
            // We Must Print A Error Message And Return.
            else
            {
                cout << "Error: Missing File Name, Please Try Again." << endl;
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