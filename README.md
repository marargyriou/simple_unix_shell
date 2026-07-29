#  MyShell – A Simple UNIX Shell in C

A lightweight, custom UNIX shell written in C. Supports:
- **Pipelines** (`|`) to chain commands
- **Output redirection** (`>` and `>>`)
- **Input redirection** (`<`)
- **Built-in `exit` command**

##  Compilation & Usage

### Compile with `make`
```bash
make
```

### Or manually with `gcc`
```bash
gcc -Wall -Wextra -O2 -o myshell myshell.c
```

### Run
```bash
./myshell
```

##  Examples

```bash
my_shell$ ls -l | grep ".c" > files.txt
my_shell$ cat < input.txt
my_shell$ echo "Hello, world!" >> log.txt
my_shell$ exit
```

##  Implementation Details

- Uses `fork()` and `execvp()` for command execution.
- Handles pipelines by connecting processes with `pipe()` and `dup2()`.
- Redirections managed with `open()` and `dup2()`.

##  Requirements

- **Linux** or **WSL** (Windows Subsystem for Linux) – because it uses POSIX system calls (`unistd.h`, `sys/wait.h`, etc.)