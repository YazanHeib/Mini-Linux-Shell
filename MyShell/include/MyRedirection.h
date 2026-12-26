#ifndef MYSHELL_MYREDIRECTION_H
#define MYSHELL_MYREDIRECTION_H

#include <fcntl.h>
#include <fstream>
#include <iostream>
#include <string>
#include <unistd.h>
#include <vector>

using namespace std;

/**
 * Redirects standard input and output to files and restores the original
 * streams.
 */
class MyRedirection
{

  private:
    /**
     * Saved streams and open files use -1 to indicate an unused descriptor.
     */
    int originalStdin = -1, originalStdout = -1, inputFile = -1, outputFile = -1;

    /**
     * Closes the input file if open and restores standard input.
     */
    void returnToStdin();

    /**
     * Closes the output file if open and restores standard output.
     */
    void returnToStdout();

    /**
     * Redirects standard input from a file.
     * @param filename Path to the input file.
     * @return True if input redirection succeeds.
     */
    bool openAndReadIn(const string &filename);

    /**
     * Redirects standard output to a file, creating or truncating it.
     * @param filename Path to the output file.
     * @return True if output redirection succeeds.
     */
    bool openAndPrintOut(const string &filename);

    /**
     * Closes a file descriptor unless it is invalid or protected.
     * @param fd File descriptor to close.
     * @param protectedFd File descriptor that must remain open.
     */
    void closeStd(int fd, int protectedFd);

  public:
    /**
     * Applies redirections in order and attempts to restore the streams on
     * failure.
     * @param params Alternating redirection operators (`<` or `>`) and filenames.
     * @return True if all redirections succeed.
     */
    bool readRedirect(const vector<string> &params);

    /**
     * Restores the original standard streams and closes the saved descriptors.
     */
    void closeRedirection();
};

#endif // MYSHELL_MYREDIRECTION_H