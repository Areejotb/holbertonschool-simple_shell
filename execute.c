#include "shell.h"

/**
* print_permission_denied - print sh-compatible error (static)
* @prog: program name
* @cmd: command
* Return: void
*/
static void print_permission_denied(const char *prog, const char *cmd)
{
	fprintf(stderr, "%s: 1: %s: Permission denied\n", prog, cmd);
}

/**
* execute_command - fork/exec/wait a resolved command
* @argv: token array (argv[0] = full path)
* @envp: environment
* @prog: program name for errors
*
* Return: exit status of child (or 127 on failure)
*/
int execute_command(char **argv, char **envp, const char *prog)
{
	pid_t pid;
	int status = 0;

	pid = fork();
	if (pid == -1)
	{
		perror(prog);
		return (1);
	}
	if (pid == 0)
	{
		execve(argv[0], argv, envp);
		if (errno == EACCES)
			print_permission_denied(prog, argv[0]);
		else
			print_not_found(prog, argv[0]);
		_exit(127);
	}
	if (waitpid(pid, &status, 0) == -1)
		return (1);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}
