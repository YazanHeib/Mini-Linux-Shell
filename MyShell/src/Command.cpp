#include "Command.h"

Command::Command(const string &userCommand) : isFinish(false)
{
    splitTheCommand(userCommand);
}

Command::~Command() = default;

void Command::splitTheCommand(const std::string &userCommand)
{
    this->command = getTheCommand(userCommand);
    initParametersVector(userCommand);
}

string Command::getTheCommand(const std::string &commandStr)
{
    istringstream iss(commandStr);
    string firstWord;

    iss >> firstWord;
    return firstWord;
}

void Command::initParametersVector(const std::string &commandStr)
{
    std::istringstream iss(commandStr);
    std::string token;

    while (iss >> token)
    {
        parameters.push_back(token);
    }
    // An '&' between arguments stays in the command.
    if (!parameters.empty() && parameters.back() == "&")
    {
        isFinish = true;
        parameters.pop_back();
    }
}

bool Command::getIsFinish() const
{
    return isFinish;
}

void Command::setIsFinish(bool value)
{
    isFinish = value;
}

string Command::getCommand() const
{
    return command;
}

void Command::setCommand(const string &value)
{
    command = value;
}

vector<string> Command::getParameters() const
{
    return parameters;
}