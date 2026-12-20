#include "shell.h"

/**
 * parse_args - Splits a command line into arguments.
 * @line: Input line to tokenize.
 *
 * Return: NULL-terminated array of arguments, or NULL on failure.
 */
static char **parse_args(char *line)
{
	char **args;
	char *token;
	size_t cap = 16, i = 0;

	args = malloc(sizeof(char *) * cap);
	if (!args)
		return (NULL);
	token = strtok(line, " \t\r\n");
	while (token)
	{
		if (i + 1 >= cap)
		{
			char **tmp;

			cap *= 2;
			tmp = realloc(args, sizeof(char *) * cap);
			if (!tmp)
			{
				free(args);
				return (NULL);
			}
			args = tmp;
		}
		args[i++] = token;
		token = strtok(NULL, " \t\r\n");
	}
	args[i] = NULL;
	return (args);
}

/**
 * exec_cmd - Forks and executes a command with arguments.
 * @args: NULL-terminated argument vector.
 * @prog_name: Name of the shell program (argv[0]).
 *
 * Return: 0 on success, -1 on fork failure.
 */
int exec_cmd(char **args, char *prog_name)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror(prog_name);
		return (-1);
	}
	if (pid == 0)
	{
		if (execve(args[0], args, environ) == -1)
		{
			perror(prog_name);
			_exit(EXIT_FAILURE);
		}
	}
	else
	{
		wait(&status);
	}
	return (0);
}

/**
 * main - Entry point for simple shell.
 * @argc: Argument count.
 * @argv: Argument vector.
 *
 * Return: Always 0.
 */
int main(int argc, char **argv)
{
	char *line = NULL, **args;
	size_t len = 0;
	ssize_t nread;
	int interactive;

	(void)argc;
	interactive = isatty(STDIN_FILENO);
	while (1)
	{
		if (interactive)
			write(STDOUT_FILENO, "#cisfun$ ", 9);
		nread = getline(&line, &len, stdin);
		if (nread == -1)
		{
			if (interactive)
				write(STDOUT_FILENO, "\n", 1);
			break;
		}
		args = parse_args(line);
		if (!args)
			continue;
		if (args[0])
			exec_cmd(args, argv[0]);
		free(args);
	}
	free(line);
	return (0);
}
