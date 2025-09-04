#ifndef MYSHELL_MYREDIRECTION_H
#define MYSHELL_MYREDIRECTION_H


#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <fstream>
#include <fcntl.h>

using namespace std;


class MyRedirection {

private:

    int originalStdin = -1, originalStdout = -1, inputFile = -1, outputFile = -1;


    /**
     * At This Method Will Restore The Output Stream To The Standard Output Stream.
     * Also Will Closing The Output File.
     */
    void returnToStdin();


    /**
     * At This Method Will Restore The Input Stream To The Standard Input Stream, After We Read The Input.
     * Also Will Closing The Input File.
     */
    void returnToStdout();


    /**
     * At This Method Will Open The Input File, And Read The Input.
     */
    void openAndReadIn(const string& filename);


    /**
     * At This Method Will Open The Output File,
     * And Print All The Command Output Into.
     */
    void openAndPrintOut(const string& filename);


    /**
     * This Method Will Get An STD And Check If It's Open, And Will Close It.
     */
     void closeStd(int std);


public:

    /**
     * At This Method Will Read All The Argv of The User Command And Rescue The File Name From And Send It To The Suitable Method.
     * @param args The Vector Of The The User Command.
     */
    void readRedirect(const vector<string>& params);


    /**
     * At This Method We Will Close All The Redirection, And Return To The Standrt Input/Output.
     */
    void closeRedirection();

};


#endif //MYSHELL_MYREDIRECTION_H
