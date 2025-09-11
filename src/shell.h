// shell.h
/////////////////////////////////////////////
//      makefile for my c shell       ///
//      handcrafted <3 by Manya Jain   ///
/////////////////////////////////////////

#ifndef SHELL_H
#define SHELL_H

// enable posix and x/open features
#define _POSIX_C_SOURCE 200809L
#define _XOPEN_SOURCE 700

#include <stdio.h>              // standard input/output functions ; 
#include <stdlib.h>             // for malloc, free, exit ; 
#include <string.h>             // for strcpy, strlen, strtok ; 
#include <unistd.h>             // for fork, execvp, chdir, getcwd ; 
#include <sys/wait.h>           // for waitpid ; 
#include <errno.h>              // for errno and perror ; 
#include <pwd.h>                // for getpwuid, getpwnam ; 
#include <limits.h>             // for path_max, host_name_max ; 
#include <signal.h>             // for signal handling ; 
#include <fcntl.h>              // for open, dup2, close ; 
#include <ctype.h>              // for isspace ; 





// SETTINGS
// global variables for shell state
// maximum length of a command input
#define MAX_COMMAND_LENGTH 1000
// maximum number of arguments for a command
#define MAX_ARGS 10
// maximum number of commands to store in history
#define MAX_HISTORY_SIZE 20
// name of the history file, stored in the user's home directory
#define HISTORY_FILE_NAME "/.msh_history"




extern char *home_folder;
extern char *prev_folder;
extern pid_t fg_child_pid;
extern char *history_commands[MAX_HISTORY_SIZE];
extern int history_count;
extern FILE *history_file_ptr;

// utility functions
// trims leading and trailing whitespace from a string
char *trim_whitespace(char *str);
// tokenizes the input string into arguments, handles redirection and bg flag
char **tokenize_input(char *input, int *num_args, int *is_bg, char **input_file, char **output_file);
// frees memory allocated for tokens
void free_tokens(char **tokens);

// prompt functions
// displays the shell prompt
void display_prompt();

// built-in command functions
int execute_builtin_command(char **args);
void builtin_echo(char **args);
void builtin_pwd();
int  builtin_help();
int builtin_cd(char **args);
void builtin_history();
void handle_ctrl_d();

// process management functions
// executes an external command in fg or bg with optional redirection
void execute_external_command(char **args, int is_bg, char *input_file, char *output_file);

// history management functions
void load_history();
void save_history();
void add_to_history(char *command);

// signal handling functions
// sets up custom signal handlers for sigint (ctrl+c) and sigchld (child process status change)
void setup_signal_handlers();
void handle_sigint(int signum);
void handle_sigchld(int signum);

#endif // SHELL_H
