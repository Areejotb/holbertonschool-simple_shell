#include "shell.h"
/**
* is_builtin - check if cmd is a built-in
* @cmd: command name
*
* Return: 1 if built-in, 0 otherwise
*/
int is_builtin(const char *cmd)
{
	if (!cmd)
		return (0);
	return (strcmp(cmd, "exit") == 0 || strcmp(cmd, "env") == 0);
}

/**
* handle_builtin - execute a built-in command
* @argv: token array
* @envp: environment
* @last_status: previous exit status
*
* Return: -1 to exit shell, else new status
*/
int handle_builtin(char **argv, char **envp, int last_status)
{
	int i;

	if (strcmp(argv[0], "exit") == 0)
		return (-1);
	if (strcmp(argv[0], "env") == 0)
	{
		for (i = 0; envp && envp[i]; i++)
			printf("%s\n", envp[i]);
		fflush(stdout);
		return (last_status);
	}
	return (last_status);
}
