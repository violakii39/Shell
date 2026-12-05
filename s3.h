#ifndef _S3_H_
#define _S3_H_

///See reference for what these libraries provide
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

#include <stdbool.h>

#include <glob.h>
#include <readline/readline.h>
#include <readline/history.h>

///Constants for array sizes, defined for clarity and code readability
#define MAX_LINE 1024
#define MAX_ARGS 128
#define MAX_COMS 128
#define MAX_PROMPT_LEN 256

///Enum for readable argument indices (use where required)
enum ArgIndex
{
    ARG_PROGNAME,
    ARG_1,
    ARG_2,
    ARG_3,
};

///With inline functions, the compiler replaces the function call 
///with the actual function code;
///inline improves speed and readability; meant for short functions (a few lines).
///the static here avoids linker errors from multiple definitions (needed with inline).
static inline void reap()
{
    wait(NULL);
}

//initialize lwd
void init_lwd(char *lwd);

///Shell I/O and related functions (add more as appropriate)
void read_command_line(char line[]);
void construct_shell_prompt(char shell_prompt[]);
void parse_command(char line[], char *args[], int *argsc);
int split_operators(char *token, char *args[], int *argsc);

///Child functions (add more as appropriate)
void child(char *args[], int argsc);

///Program launching functions (add more as appropriate)
void launch_program(char *args[], int argsc, char *lwd);


bool command_with_redirection(char line[]);
void launch_program_with_redirection(char *args[], int argsc);
void configure_redirection_dup(char *args[], int argsc);

typedef struct{
    char **args;
    int argsc;
    bool pipe_to_next;
    bool is_subshell;
} command;

int group_commands(char *args[], int argsc, command commands[]);
void execute_commands(command commands[], int commandc, char *lwd);

int expand_argument(char *arg, glob_t *matches);
int expand_arguments(char *args[], int argsc, char *expanded_args[], glob_t matches[]);
#endif