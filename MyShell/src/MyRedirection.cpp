#include "MyRedirection.h"


// Open The File, And Refer The Program Output.
void MyRedirection::readRedirect(const vector<string>& params)
{
    // Reading The Redirection Vector.
    for (int i = 0; i + 1 < params.size(); i += 2) {

        // Read The Redirect Operator And The FileName.
        const string redOperator = params[i];
        const string fileName = params[i + 1];

        // Check If We Will Print Into A File, And Send The File Name 'openAndPrintOut' Function.
        if (redOperator == ">")
        {
            openAndPrintOut(fileName);
        }
        // Check If We Will Read From File, And Send The File Name 'openAndReadIn' Function.
        else if (redOperator == "<")
        {
            openAndReadIn(fileName);
        }
    }
}


// Open The File, And Refer The Program Input.
void MyRedirection::openAndReadIn(const string& filename)
{
    inputFile = open(filename.c_str(), O_RDONLY);

    // Check If The Not Open, And Print Relevant Message.
    if (inputFile < 0)
    {
        cout << "Error: Couldn't Open" << filename << " File, Please Try Again." << endl;
        return;
    }

    closeStd(originalStdin);

    // Save The Original Buffer Of 'cin', And Refer The Program Input To The File To Read The Input.
    originalStdin = dup(STDIN_FILENO);

    //Check if The 'dup2' Failes.
    if (dup2(inputFile, STDIN_FILENO) == -1)
    {
        cout << "Error: Failed To Redirect The Input With dup2." << endl;
        close(inputFile);
        return;
    }
}


// Open The Output File And Refer The Program Output.
void MyRedirection::openAndPrintOut(const string& filename)
{

    outputFile = open(filename.c_str(), O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);

    // Check If The Not Open, And Print Relevant Message.
    if (outputFile < 0)
    {
        cout << "Error: Couldn't Open" << filename << " File, Please Try Again." << endl;
        return;
    }

    closeStd(originalStdout);

    // Save The Original Buffer Of 'cout', And Refer The Program Output To The File To Read The Output.
    originalStdout = dup(STDOUT_FILENO);

    // Check if dup2 Fails.
    if (dup2(outputFile, STDOUT_FILENO) == -1)
    {
        cout << "Error: Failed To Redirect The Output With dup2." << endl;
        close(outputFile);
        return;
    }
}


// Close The Input File, And Return The Input Stream To 'cin'
void MyRedirection::returnToStdin()
{
    // Check If The Input File Descriptor Is Valid.
    if (inputFile != -1)
    {
        // Close The Input File.
        close(inputFile);
        inputFile = -1;
    }

    // Return To The Original Stdin And Close The Saved One.
    if (originalStdin != -1)
    {
        dup2(originalStdin, STDIN_FILENO);

        close(originalStdin);
        originalStdin = -1;
    }
}


// Close The Output File, And Return The Input Stream To 'cout'.
void MyRedirection::returnToStdout()
{
    // Check If The Input File Descriptor Is Valid.
    if (outputFile != -1)
    {
        // Close The Output File.
        close(outputFile);
        outputFile = -1;
    }

    // Return To The Original Stdout And Close The Saved One.
    if (originalStdout != -1)
    {
        dup2(originalStdout, STDOUT_FILENO);

        close(originalStdout);
        originalStdout = -1;
    }
}


// This Method Will Close The Redirection By 'returnToStdout' And 'returnToStdout' Method.
void MyRedirection::closeRedirection() {
    returnToStdin();
    returnToStdout();
}



void MyRedirection::closeStd(int std)
{
    if (std != -1)
    {
        close(std);
    }
}