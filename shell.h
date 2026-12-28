#ifndef SHELL_H
#define SHELL_H

#include <stddef.h>   /* size_t */
#include <stdio.h>    /* printf, fprintf */
#include <stdlib.h>   /* malloc, free, exit */
#include <unistd.h>   /* fork, execve, access */
#include <string.h>   /* strtok, strlen, strcmp */
#include <sys/wait.h> /* waitpid */
#include <sys/types.h>

/* ===== Constants / Globals ===== */

#define PROMPT      "#cisfun$ "
#define PROMPT_LEN  10

extern const char *g_prog_name;

extern char **environ;

/* ===== Function Prototypes ===== */

int read_line(char **line, size_t *cap);

/* يقسّم السطر إلى مصفوفة tokens (argv) منتهية بـ NULL.
 * يعيد المصفوفة، ويخزّن عدد العناصر في *count. */
char **tokenize(char *line, size_t *count);

/* يبحث عن المسار الكامل للأمر cmd داخل متغير PATH في envp.
 * يعيد مسارًا مخصصًا (malloc) أو NULL إذا لم يوجد. */
char *resolve_path(const char *cmd, char **envp);

/* ينفّذ الأمر عبر fork + execve.
 * يعيد حالة الخروج (exit status) للأمر. */
int execute_command(char **argv, char **envp, const char *prog);

/* يتحقق إن كان cmd أمرًا داخليًا (builtin) مثل exit / env.
 * يعيد 1 إذا كان builtin، و0 خلاف ذلك. */
int is_builtin(const char *cmd);

/* ينفّذ أمرًا داخليًا ويحدّث *status.
 * يعيد 1 إذا نُفّذ، و0 إذا لم يكن builtin. */
int handle_builtin(char **argv, char **envp, int *status);

/* يحرّر مصفوفة argv وكل عناصرها. */
void free_argv(char **argv);

/* يطبع رسالة "not found" على stderr بصيغة:
 *   <prog>: 1: <cmd>: not found
 */
void print_not_found(const char *prog, const char *cmd);

#endif /* SHELL_H */
