#ifndef MYSHELL_MYHISTORY_H
#define MYSHELL_MYHISTORY_H


#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;


/**
 * Class To Manage The History Of The Commands.
 */
class MyHistory {

private:
    vector<string> terminalHistory;
    const string fileName;


public:


    /**
     * Default Constructor For MyHistory.
     *
     * Initializes The History System And Sets The Default Filename To 'history.txt' For Saving History.
     */
    MyHistory();


    /**
     * Desstructor
     */
     ~MyHistory();


    /**
     * @brief Add A new User Command To The Command's Victor.
     *
     * @param userCommand The Users Commands.
     */
    void addCommand(const string& userCommand);


    /**
     * @brief Print The Command To The Standard Output.
     */
    void printHistory();


    /**
     * @brief Write All The Command To 'history.txt' File, And Save It.
     */
    void writeToFile();


};


#endif //MYSHELL_MYHISTORY_H
