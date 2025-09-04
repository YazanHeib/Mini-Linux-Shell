#include "Shell.h"


// C'tor.
Shell::Shell() :  history(new MyHistory()), cmdExecut(new CmdExecut()), jobs(new MyJobs()), pipedCmdExecut(new PipedCmdExecut())
{
}


// D'tor.
Shell::~Shell()
{
    delete history;
    delete jobs;
    delete cmdExecut;
    delete pipedCmdExecut;
}


// Return The Location.
char * Shell::getLocation()
{
    char cwd[PATH_MAX];
    return getcwd(cwd, sizeof(cwd));
}


//Print The Start Message Function.
void Shell::printHelloMessage()
{
    cout << R"(
╔════════════════════════════════════════════════════════╗
║              Welcome to Excellenteam Shell             ║
║              Developed by Yazan Heib                   ║
║              Powered on Linux                          ║
╚════════════════════════════════════════════════════════╝
Type Your Command Below. To Exit, Type 'exit'.
)" << std::endl;
}


// Run The Terminal Method.
void Shell::printExitMessage()
{
    cout << R"(
╔════════════════════════════════════════════════════════╗
║         Exiting Excellenteam Shell. See You Soon!      ║
╚════════════════════════════════════════════════════════╝
)" << std::endl;
}


// Run The Sell Method.
void Shell::run()
{
    // Print The Start Message.
    printHelloMessage();

    cout << "\nTerminal@Excellenteam-" << getLocation() << " $ ";

    while (getline(cin, input))
    {

        Command command(input);
        string cmd = command.getCommand();

        // Add The Command To The History.
        history->addCommand(cmd);

        if (!input.empty())
        {
            // Check The Input If The Input Is Not Empty, And Start With The BuiltIn Methods.
            if (cmd == "exit")
            {
                break;
            }

            // Check If The User Want The History.
            else if (cmd == "myhistory")
            {
                history->printHistory();
            }

            // Check If The User Want The Jobs.
            else if (cmd == "myjobs")
            {
                jobs->printMyJobs();
            }

            // If The Command Is 'cd'.
            else if (cmd == "cd")
            {
                // Check The Parameters And Run The Command.
                if (command.getParameters().size() > 1)
                    chdir(command.getParameters()[1].c_str());
            }

            // If Command Is Not BuiltIn.
            else
            {
                // Find If We Have A Pipe In The Command, Will Handle It In The 'PipedCmdExecut' Class.
                vector<string> fullCommand = command.getParameters();
                if (find(fullCommand.begin(), fullCommand.end(), "|") != fullCommand.end())
                {
                    pipedCmdExecut->executePipeCmd(command, *jobs);
                }
                // Other Is Normal Command And Will Handle It Like Normal Command (In Part 1).
                else
                {
                    cmdExecut->execute(command, *jobs);
                }
            }
        }

        cout << "\nTerminal@Excellenteam-" << getLocation() << " $ ";
    }

    // Print All The History To File, And Close The Program.
    history->writeToFile();
    printExitMessage();
}