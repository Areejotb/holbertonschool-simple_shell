#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <errno.h>

#define PROMPT "#cisfun$ "
#define PROMPT_LEN 10

extern char **environ;
extern const char *g_prog_name;

int    read_line(char **line, size_t *cap);
char **tokenize(char *line, int *count);
char  *resolve_path(const char *cmd, char **envp);
int    execute_command(char **argv, char **envp, const char *prog);
int    is_builtin(const char *cmd);
int    handle_builtin(char **argv, char **envp, int last_status);
void   free_argv(char **argv);
void   print_not_found(const char *prog, const char *cmd);

#endif /* SHELL_H */
