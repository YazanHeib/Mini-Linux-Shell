#include "MyHistory.h"


// C'tor.
MyHistory::MyHistory() : fileName("history.txt"), terminalHistory{} {}


// D'tor.
MyHistory::~MyHistory() = default;


// Add A New Command To The History Command's Vector.
void MyHistory::addCommand(const string& userCommand)
{
    terminalHistory.push_back(userCommand);
}


// Print The Command's To Standard Output Function.
void MyHistory::printHistory()
{
    for (int i = 0; i < terminalHistory.size() ; i++)
    {
        // Get The Command Without The Parameters.
        istringstream iss(terminalHistory[i]);
        string commandName;
        iss >> commandName;

        // Print The Command To Standard Output.
        cout << " " << i + 1 << " " << commandName << std::endl;
    }
}


// Print All The Command's To File And Save It.
void MyHistory::writeToFile()
{
    ofstream file(fileName);

    // Check If The File Is Opened, OtherWise Print An Error Message.
    if (!file.is_open())
    {
        cout << "\nError: Couldn't Open The File, Please Try Again." << endl;
        return;
    }

    for (const auto& command : terminalHistory)
    {
        file << command << endl;
    }

    // Closing The File.
    file.close();
}