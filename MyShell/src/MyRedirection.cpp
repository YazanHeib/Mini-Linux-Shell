#include "MyRedirection.h"

bool MyRedirection::readRedirect(const vector<string> &params)
{
    if (params.size() % 2 != 0)
    {
        cerr << "Error: Missing File Name, Please Try Again." << endl;
        closeRedirection();
        return false;
    }

    // A later output redirection can replace an earlier one after the first file has been
    // truncated.
    for (size_t i = 0; i < params.size(); i += 2)
    {

        const string redOperator = params[i];
        const string fileName = params[i + 1];
        bool success = false;

        if (fileName.empty() || fileName == "<" || fileName == ">")
        {
            cerr << "Error: Missing File Name, Please Try Again." << endl;
            closeRedirection();
            return false;
        }

        if (redOperator == ">")
        {
            success = openAndPrintOut(fileName);
        }
        else if (redOperator == "<")
        {
            success = openAndReadIn(fileName);
        }
        else
        {
            cerr << "Error: Invalid Redirection Operator." << endl;
        }

        if (!success)
        {
            closeRedirection();
            return false;
        }
    }
    return true;
}

bool MyRedirection::openAndReadIn(const string &filename)
{
    // Save stdin only once so repeated redirections can restore the original input.
    if (originalStdin == -1)
    {
        originalStdin = dup(STDIN_FILENO);
        if (originalStdin == -1)
        {
            cerr << "Error: Failed To Save The Input With dup." << endl;
            return false;
        }

        // Keep the backup for cleanup, but close it automatically on a successful exec.
        if (fcntl(originalStdin, F_SETFD, FD_CLOEXEC) == -1)
        {
            cerr << "Error: Failed To Set Close On Exec." << endl;
            return false;
        }
    }

    inputFile = open(filename.c_str(), O_RDONLY);

    if (inputFile < 0)
    {
        cerr << "Error: Couldn't Open " << filename << " File, Please Try Again." << endl;
        return false;
    }

    if (dup2(inputFile, STDIN_FILENO) == -1)
    {
        cerr << "Error: Failed To Redirect The Input With dup2." << endl;
        return false;
    }

    closeStd(inputFile, STDIN_FILENO);
    inputFile = -1;
    return true;
}

bool MyRedirection::openAndPrintOut(const string &filename)
{

    // Keep the original stdout even if the command redirects output more than once.
    if (originalStdout == -1)
    {
        originalStdout = dup(STDOUT_FILENO);
        if (originalStdout == -1)
        {
            cerr << "Error: Failed To Save The Output With dup." << endl;
            return false;
        }

        if (fcntl(originalStdout, F_SETFD, FD_CLOEXEC) == -1)
        {
            cerr << "Error: Failed To Set Close On Exec." << endl;
            return false;
        }
    }

    outputFile = open(filename.c_str(), O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);

    if (outputFile < 0)
    {
        cerr << "Error: Couldn't Open " << filename << " File, Please Try Again." << endl;
        return false;
    }

    if (dup2(outputFile, STDOUT_FILENO) == -1)
    {
        cerr << "Error: Failed To Redirect The Output With dup2." << endl;
        return false;
    }

    // After dup2(), stdout still refers to the file when this descriptor is closed.
    closeStd(outputFile, STDOUT_FILENO);
    outputFile = -1;
    return true;
}

void MyRedirection::returnToStdin()
{
    if (inputFile != -1)
    {
        close(inputFile);
        inputFile = -1;
    }

    if (originalStdin != -1)
    {
        if (dup2(originalStdin, STDIN_FILENO) == -1)
        {
            cerr << "Error: Failed To Restore The Input With dup2." << endl;
        }
        close(originalStdin);
        originalStdin = -1;
    }
}

void MyRedirection::returnToStdout()
{
    if (outputFile != -1)
    {
        close(outputFile);
        outputFile = -1;
    }

    if (originalStdout != -1)
    {
        if (dup2(originalStdout, STDOUT_FILENO) == -1)
        {
            cerr << "Error: Failed To Restore The Output With dup2." << endl;
        }
        close(originalStdout);
        originalStdout = -1;
    }
}

void MyRedirection::closeRedirection()
{
    returnToStdin();
    returnToStdout();
}

void MyRedirection::closeStd(int fd, int protectedFd)
{
    if (fd != -1 && fd != protectedFd)
    {
        close(fd);
    }
}