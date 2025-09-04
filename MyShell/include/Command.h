#ifndef MYSHELL_COMMAND_H
#define MYSHELL_COMMAND_H


#include <iostream>
#include <sstream>
#include <vector>

using namespace std;


/**
 * This Class Will Describe A Command That Will Given By The User.
 */
class Command {

private:

    bool isFinish;
    string command;
    vector<string> parameters;


    /**
     * At This Method Will Get The Command That The User Is Give.
     */
    string getTheCommand(const string& command);


    /**
     * At This Method Will Init The Command Parameters Vector.
     */
    void initParametersVector(const string& command);


    /**
     * This Method Will Split The Command.
     */
    void splitTheCommand(const string& userCommand);

public:

    /**
     * Constructor.
     * @param userCommand
     */
    Command(const string& userCommand);


    /**
     * Destructor.
     */
    ~Command();

    /**
     * Getter Of The Filed 'status'.
     * @return The Run Status Of The Command.
     */
    bool getIsFinish() const;


    /**
     * Setter Of The Field 'status'.
     * @param isFinish
     */
    void setIsFinish(bool isFinish);


  
    string getCommand() const;


    /**
     * Setter Of The Field 'command'.
     * @param newCommand
     */
    void setCommand(const string& newCommand);


    /**
     * Getter Of The Field Command.
     * @return Parameters Of The Command.
     */
    vector<string> getParameters() const;



};


#endif //MYSHELL_COMMAND_H
