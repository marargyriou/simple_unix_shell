#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_CMD 1024
#define MAX_ARGS 64

//functions
void tokenization(char *input, char *args[]);
void handle_redirections(char *args[]);
void execute_command(char *cmd_str);
void execute_pipeline(char *left_cmd, char *right_cmd);

int main() {
    char buffer[MAX_CMD];

    while (1) {
        printf("my_shell$ ");
        fflush(stdout);

        //read command
        if (fgets(buffer, MAX_CMD, stdin) == NULL) break;
        buffer[strcspn(buffer, "\n")] = 0;

        //exit or empty line
        if (strcmp(buffer, "exit") == 0) break;
        if (strlen(buffer) == 0) continue;

        char *pipe_pos = strchr(buffer, '|');
        if (pipe_pos != NULL) 
        {
            *pipe_pos = '\0';
            execute_pipeline(buffer, pipe_pos + 1);
        } 
        else 
        {
            //simple command
            pid_t pid = fork();
            if (pid == -1) 
            {
                perror("Fork failed");
            } 
            else if (pid == 0) 
            {
                execute_command(buffer);
            } 
            else {
                wait(NULL);
            }
        }
    }
    return 0;
}

void tokenization(char *input, char *args[]) 
{
    int count = 0;
    char *token = strtok(input, " \t\n");
    while (token != NULL && count < MAX_ARGS - 1)
    {
        args[count++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[count] = NULL;
}

void handle_redirections(char *args[]) 
{
    int i = 0;
    while (args[i] != NULL)
    {
        //overwrite (>)
        if (strcmp(args[i], ">") == 0) 
        {
            args[i] = NULL;
            int fd = open(args[i+1], O_WRONLY | O_CREAT | O_TRUNC, 0600);
            
            if (fd < 0) { perror("Error opening file"); exit(1); }
            
            dup2(fd, STDOUT_FILENO);
            close(fd);
            return;
        } 
        
        //append (>>)
        else if (strcmp(args[i], ">>") == 0)
        {
            args[i] = NULL;
            int fd = open(args[i+1], O_WRONLY | O_CREAT | O_APPEND, 0600);
            
            if (fd < 0) { perror("Error opening file"); exit(1); }

            dup2(fd, STDOUT_FILENO);
            close(fd);
            return;
        }
        //input (<)
        else if (strcmp(args[i], "<") == 0)
        {
            args[i] = NULL;
            int fd = open(args[i+1], O_RDONLY);
            
            if (fd < 0) { perror("Error opening file"); exit(1); }

            dup2(fd, STDIN_FILENO);
            close(fd);
        }
        i++;
    }
}

void execute_command(char *cmd_str)
{
    char *args[MAX_ARGS];
    
    tokenization(cmd_str, args);
    
    if (args[0] == NULL) exit(0);

    handle_redirections(args);
    
    execvp(args[0], args);
    
    //exevp failed
    perror("Execution failed");
    exit(1);
}

void execute_pipeline(char *left_cmd, char *right_cmd)
{
    int fd[2];
    
    if (pipe(fd) == -1) 
    {
        perror("Pipe failed");
        return;
    }

    //first child (left)
    if (fork() == 0) 
    {
        close(fd[0]); //close read
        dup2(fd[1], STDOUT_FILENO); //output to pipe
        close(fd[1]);
        execute_command(left_cmd);
    }

    //second child (right)
    if (fork() == 0) 
    {
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        execute_command(right_cmd);
    }

    //parent closes and waits
    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);
}