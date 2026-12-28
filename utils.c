#include "shell.h"
/**
* free_argv - free argv array (NOT elements)
* @argv: array to free
*
* Return: void
*/
void free_argv(char **argv)
{
	free(argv);
}

/**
* print_not_found - print sh-compatible error
* @prog: program name
* @cmd: command
*
* Return: void
*/
void print_not_found(const char *prog, const char *cmd)
{
	fprintf(stderr, "%s: 1: %s: not found\n", prog, cmd);
}
