#include "MyHistory.h"

MyHistory::MyHistory()
    : terminalHistory{}, fileName((std::filesystem::current_path() / "history.txt").string())
{
}

MyHistory::~MyHistory() = default;

void MyHistory::addCommand(const string &userCommand)
{
    terminalHistory.push_back(userCommand);
}

void MyHistory::printHistory()
{
    for (size_t i = 0; i < terminalHistory.size(); i++)
    {
        istringstream iss(terminalHistory[i]);
        string commandName;
        iss >> commandName;

        cout << " " << i + 1 << " " << commandName << std::endl;
    }
}

void MyHistory::writeToFile()
{
    ofstream file(fileName, ios::app);

    if (!file.is_open())
    {
        cout << "\nError: Couldn't Open The File, Please Try Again." << endl;
        return;
    }

    for (const auto &command : terminalHistory)
    {
        file << command << endl;
    }

    file.close();
}