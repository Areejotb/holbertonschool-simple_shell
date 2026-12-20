#include "shell.h"

/**
 * exec_cmd - Forks and executes a single-word command.
 * @cmd: Full path to the executable.
 * @prog_name: Name of the shell program (argv[0]).
 *
 * Return: 0 on success, -1 on fork failure.
 */
int exec_cmd(char *cmd, char *prog_name)
{
	pid_t pid;
	char *args[2];
	int status;

	args[0] = cmd;
	args[1] = NULL;

	pid = fork();
	if (pid == -1)
	{
		perror(prog_name);
		return (-1);
	}
	if (pid == 0)
	{
		if (execve(cmd, args, environ) == -1)
		{
			perror(prog_name);
			exit(EXIT_FAILURE);
		}
	}
	else
	{
		wait(&status);
	}
	return (0);
}

/**
 * main - Entry point for simple shell 0.1.
 * @argc: Argument count.
 * @argv: Argument vector.
 *
 * Return: Always 0.
 */
int main(int argc, char **argv)
{
	char *line = NULL;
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
		if (line[nread - 1] == '\n')
			line[nread - 1] = '\0';
		if (line[0] == '\0')
			continue;
		exec_cmd(line, argv[0]);
	}
	free(line);
	return (0);
}
