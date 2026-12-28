#include "shell.h"
/**
* strip_newline - remove trailing newline in place (static)
* @line: string to modify
*
*/
static void strip_newline(char *line)
{
	size_t i = 0;

	if (!line)
		return;
	while (line[i] && line[i] != '\n')
		i++;
	if (line[i] == '\n')
		line[i] = '\0';
}

/**
* read_line - read one line from stdin (interactive-aware)
* @line: pointer to buffer (managed by getline)
* @cap: pointer to capacity
*
* Return: 1 on success, 0 on EOF/error
*/
int read_line(char **line, size_t *cap)
{
	ssize_t n;

	if (isatty(STDIN_FILENO))
		write(STDOUT_FILENO, PROMPT, PROMPT_LEN);
	n = getline(line, cap, stdin);
	if (n == -1)
		return (0);
	strip_newline(*line);
	return (1);
}
```
