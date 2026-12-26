#include "Shell.h"

Shell::Shell()
    : history(new MyHistory()), jobs(new MyJobs()), cmdExecut(new CmdExecut()),
      pipedCmdExecut(new PipedCmdExecut())
{
}

Shell::~Shell()
{
    delete history;
    delete jobs;
    delete cmdExecut;
    delete pipedCmdExecut;
}

string Shell::getLocation()
{
    char cwd[PATH_MAX];

    if (getcwd(cwd, sizeof(cwd)) == nullptr)
    {
        return "Unknown";
    }
    return string(cwd);
}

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

void Shell::printExitMessage()
{
    cout << R"(
╔════════════════════════════════════════════════════════╗
║         Exiting Excellenteam Shell. See You Soon!      ║
╚════════════════════════════════════════════════════════╝
)" << std::endl;
}

void Shell::run()
{
    printHelloMessage();

    cout << "\nTerminal@Excellenteam-" << getLocation() << " $ ";

    while (getline(cin, input))
    {
        // Check for finished children after each input line, including empty lines.
        jobs->updateJobs();

        Command command(input);
        string cmd = command.getCommand();

        history->addCommand(cmd);

        if (!input.empty())
        {
            if (cmd == "exit")
            {
                break;
            }

            else if (cmd == "myhistory")
            {
                history->printHistory();
            }

            else if (cmd == "myjobs")
            {
                jobs->printMyJobs();
            }

            else if (cmd == "cd")
            {
                // Run cd in the shell so the new directory applies to later commands.
                vector<string> params = command.getParameters();
                if (params.size() > 1 && chdir(params[1].c_str()) == -1)
                {
                    perror("cd failed");
                }
            }
            else
            {
                vector<string> fullCommand = command.getParameters();
                if (find(fullCommand.begin(), fullCommand.end(), "|") != fullCommand.end())
                {
                    pipedCmdExecut->executePipeCmd(command, *jobs);
                }
                else
                {
                    cmdExecut->execute(command, *jobs);
                }
            }
        }

        cout << "\nTerminal@Excellenteam-" << getLocation() << " $ ";
    }

    history->writeToFile();
    printExitMessage();
}