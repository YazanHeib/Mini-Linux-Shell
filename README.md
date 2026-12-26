# Mini Linux Shell

## Project Description

This project is a simple Linux shell implemented in C++17 that allows users to run Linux commands.

The shell allows users to run system commands, use input and output redirection (`<`, `>`), work with pipelines (`|`), run processes in the background (`&`), and manage command history and jobs.

The implementation uses Linux system calls such as `fork`, `execv`, `waitpid`, `dup2`, and `pipe`.

The project is built using object-oriented programming (OOP), with a clear separation of responsibilities.


## Key Features 

- **Command Execution** – Run Linux commands and programs.
- **Built-in Commands** – Support `cd`, `exit`, `myhistory`, and `myjobs`.
- **Pipelines** – Connect multiple commands using `|`.
- **Input and Output Redirection** – Redirect input and output using `<` and `>`.
- **Background Execution** – Run processes in the background using `&`.
- **Job Management** – Track processes and display their status.
- **Command History** – Save and display previously used command names.


## Technologies Used

- **C++17** – Main programming language.
- **Linux** – Environment for running the shell.
- **POSIX System Calls** – Manage processes, pipes, and file descriptors.
- **CMake** – Configure and build the project.
- **Bash** – Run automated integration tests.


## Project Structure

The project is divided into several classes, each with its own responsibility.

| File | Description |
|---|---|
| `main.cpp` | Creates the `Shell` object and starts the program. |
| `Shell.h / Shell.cpp` | Manages the main loop, reads user input, and handles built-in commands (`cd`, `exit`, `myhistory`, `myjobs`). |
| `Command.h / Command.cpp` | Separates commands and arguments, and checks for background execution (`&`). |
| `CmdExecut.h / CmdExecut.cpp` | Runs regular commands using `fork` and `execv`, searches in `PATH`, and adds jobs to the list. |
| `PipedCmdExecut.h / PipedCmdExecut.cpp` | Splits pipeline commands, connects processes using pipes, and waits for foreground processes. |
| `MyRedirection.h / MyRedirection.cpp` | Handles input (`<`) and output (`>`) redirection using `dup2`. |
| `Job.h / Job.cpp` | Stores a process PID, command, and execution status. |
| `MyJobs.h / MyJobs.cpp` | Manages jobs using a map and displays their status. |
| `MyHistory.h / MyHistory.cpp` | Stores command history, displays it, and saves it to `history.txt`. |



## Build & Run

1. Create and move into the build directory:

   ```bash
   mkdir -p build
   ```

   ```bash
   cd build
   ```

2. Generate the build files using CMake:

   ```bash
   cmake ..
   ```

3. Compile the project:

   ```bash
   cmake --build .
   ```

4. Run the program:

   ```bash
   ./MyShellApp
   ```



## Usage Examples

**Basic Commands**
```bash
pwd
echo Hello World
cd ..
```

**Pipelines**
```bash
ls -l | grep cpp
echo Hello | wc -c
```

**Input and Output Redirection**
```bash
cat < file.txt
echo Hello > output.txt
```

**Background Execution**
```bash
sleep 10 &
```

**Command History**
```bash
myhistory
```

**Job Management**
```bash
myjobs
```


## Testing

The project includes 20 automated integration tests written in Bash.

The tests cover basic commands, built-in commands, pipelines, input and output redirection, background execution, command history, and error handling.

After building the project, run the following command from the project root directory:

```bash
./tests/test_shell.sh
```

All 20 integration tests passed in the tested environment.


## Credits

Developed by: **Yazan Heib**  
As part of the **Excellenteam program** at Tel-Hai Academic College