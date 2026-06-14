#ifndef MINISHELL_H
#define MINISHELL_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdio_ext.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
 

#define BUILTIN		1
#define EXTERNAL	2
#define NO_COMMAND  3
#define MAX_INPUT 100

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

typedef struct node 
{
    int pid;
    char cmd[20];
    struct node *link;
    int state; //0-stopped, 1 = running 

}NODE;

extern NODE *head;
extern int child_pid;
extern int status;

extern char *shell_path;

void scan_input(char *prompt, char *input_string);
char *get_command(char *input_string);

void copy_change(char *prompt, char *input_string);

int check_command_type(char *command);

void execute_internal_commands(char *input_str);
void execute_external_commands(char *input_str);
void signal_handler(int sig_num);
void extract_external_commands(char **external_commands);

int split_by_pipe(char *input_str, char *cmd[10]);
int is_empty(char *input_str);
void build_argv(char *input_str, char *argv[]);
void echo(char *input_str);
void trim(char *str);

void delete_first();
void print_list();
void insert_at_first(int pid, char *cmd);
void delete_pid(int pid);

#endif