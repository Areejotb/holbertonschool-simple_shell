#include "shell.h"

/**
* count_tokens - count whitespace-separated tokens (static)
* @line: input string
*
* Return: number of tokens
*/
static int count_tokens(const char *line)
{
	int count = 0, in_word = 0;
	size_t i = 0;

	if (!line)
		return (0);
	while (line[i])
	{
		if (line[i] == ' ' || line[i] == '\t' || line[i] == '\n')
			in_word = 0;
		else if (!in_word)
		{
			in_word = 1;
			count++;
		}
		i++;
	}
	return (count);
}

/**
* tokenize - split line into NULL-terminated argv
* @line: input (modified in place by strtok)
* @count: output token count
*
* Return: malloc'd array or NULL on failure/empty
*/
char **tokenize(char *line, int *count)
{
	char **argv;
	char *tok;
	int n, i = 0;

	*count = 0;
	n = count_tokens(line);
	if (n == 0)
		return (NULL);
	argv = malloc(sizeof(char *) * (n + 1));
	if (!argv)
		return (NULL);
	tok = strtok(line, " \t\n");
	while (tok)
	{
		argv[i++] = tok;
		tok = strtok(NULL, " \t\n");
	}
	argv[i] = NULL;
	*count = n;
	return (argv);
}
