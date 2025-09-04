#include "Command.h"


// Constructor.
Command::Command(const string& userCommand) : isFinish(false)
{
    splitTheCommand(userCommand);
}


// Destructor.
Command::~Command() = default;


// This Function Will Call The Function 'getTheCommand' And 'initParametersVector' And Split The Command.
void Command::splitTheCommand(const std::string &userCommand)
{
    this->command = getTheCommand(userCommand);
    initParametersVector(userCommand);
}


// At This Method Will Get The Command Name, For Example ("cd", "echo");
string Command::getTheCommand(const std::string &commandStr)
{
    istringstream iss(commandStr);
    string firstWord;

    // Get The First Token The Command
    iss >> firstWord;
    return firstWord;
}


// At This Method Will Init The Parameters Vector.
void Command::initParametersVector(const std::string &commandStr)
{
    std::istringstream iss(commandStr);
    std::string token;

    while (iss >> token)
    {
        // Check If The Parameter Is '&', Which Indicates A Background Process.
        if (token == "&")
        {
            isFinish = true;
        }
        // Otherwise, Add The Token To The Vector.
        else
        {
            parameters.push_back(token);
        }
    }
}


// 'isFinish' Getter.
bool Command::getIsFinish() const
{
    return isFinish;
}


// 'isFinish' Setter.
void Command::setIsFinish(bool value)
{
    isFinish = value;
}


// 'command' Getter.
string Command::getCommand() const
{
    return command;
}


// 'command' Setter.
void Command::setCommand(const string &value)
{
    command = value;
}


// 'parameters' Getter.
vector<string> Command::getParameters() const
{
    return parameters;
}


