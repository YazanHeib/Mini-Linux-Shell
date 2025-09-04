# Mini Linux Shell

## Project Description

This project is a realization in C++ of a simple shell simulating the behavior of a Linux terminal.  
This system allows running system commands, working with chain commands (&), working with input and output redirection (`<`, `>`), working with pipelines (`|`), and running processes in the background, as well as managing the user command history and jobs.  
The realization is based on Linux system calls (`fork`, `execv`, `waitpid`, `dup2`, `pipe`).  
The project is built using object-oriented programming (OOP), with a clear separation of responsibilities.



## File Structure

### main.cpp
The program entry point, creates a Shell object and runs it.

### Shell.h / Shell.cpp

- Manages the main loop of the program.
- Prints the opening and closing messages.
- Reads a command from user input and deciphers it.
- Supports built-in commands, such as:
  - exit: finish and exit the shell
  - myhistory: print all command history
  - cd: change directory
  - myjobs: print the jobs list

### Command.h / Command.cpp

- Analyzes the user command.
- Separates the command and the parameters.
- Identifies if there is an `&` at the end of the line for running the command in the background.

### CmdExecut.h / CmdExecut.cpp 

- Responsible for running regular commands (without a pipe).
- Checks if the command exists in a full path or in `PATH`.
- Creates a new process (`fork`) and runs the command using `execv`.
- Manages I/O redirection using `MyRedirection`.
- Saves the new job in the jobs data structure.

### PipedCmdExecut.h / PipedCmdExecut.cpp 

- Responsible for running commands that contain a pipe.
- Breaks down the command into subcommands.
- Creates a pipe between processes, runs each process separately, and connects them.
- Waits for all processes in the pipeline to finish.

### Job.h / Job.cpp 

- Represents a single job in the system.
- Contains the PID of the process, the command, and the status (running / finished).

### MyJobs.h / MyJobs.cpp

- Manages all active jobs in the system.
- Stores each job in a map with the PID as the key.
- Can print the list of all jobs.

### MyHistory.h / MyHistory.cpp 

- Stores the history of all commands given by the user.
- Can print them to the shell.
- When the shell program finishes, saves them to a file `history.txt`.

### MyRedirection.h / MyRedirection.cpp 

- Responsible for input (`<`) and output (`>`) redirection.
- Uses the (`dup2`) function to redirect output/input to files instead of stdin/stdout.
- Restores the input/output streams to the original state after the command finishes.



## Build & Run Instructions

1. Create and move into the build directory:
   ```bash
   mkdir build
   cd build

2. Generate the build files using CMake:
   ```bash
   cmake ..

3. Compile the project:
   ```bash
   make

4. Run the program:
   ```bash
   ./<script-name>



Examples of use:

- Standard command:
   1. echo "Hello World"
   2. cd myfiles

- Command with pipes:
   1. ls -l | grep cpp

- input & output redirect 
   1. cat < file.txt
   2. echo hello > hello

- Running in the background:
   1. sleep 10 &

- print the commands history:
   1. myhistory

- print the shell jobs:
   1. myjobs



## Credits

Developed by: **Yazan Heib**  
As part of the **Excellent program** at Tel-Hai Academic College


