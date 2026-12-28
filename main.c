#include "shell.h"

const char *g_prog_name = "hsh";

/**
* shell-loop - enfinty loop to get line
* @envp: environment
*
* Return: last exit status
*/
static int shell_loop(char **envp)
{
	char *line = NULL;
	size_t cap = 0;
	char **argv = NULL;
	char *path = NULL;
	int count = 0, status = 0;

	while (read_line(&line, &cap))
	{
		argv = tokenize(line, &count);
		if (!argv)
			continue;
		if (is_builtin(argv[0]))
		{
			if (strcmp(argv[0], "exit") == 0)
			{
				free_argv(argv);
				break;
			}
			status = handle_builtin(argv, envp, status);
		}
		else
		{
			path = resolve_path(argv[0], envp);
			if (!path)
			{
				print_not_found(g_prog_name, argv[0]);
				status = 127;
			}
			else
			{
				argv[0] = path;
				status = execute_command(argv, envp, g_prog_name);
				free(path);
			}
		}
		free_argv(argv);
	}
	free(line);
	if (status == -1)
    	status = 0;
	return (status);
}




/**
* main - start point
* @argc: arg count
* @argv: arg vector
* @envp: environment
*
* Return: last comand status
*/

int main(int argc, char **argv, char **envp)
{
	(void)argc;

	if (argv && argv[0])
		g_prog_name = argv[0];

	return (shell_loop(envp));
}
