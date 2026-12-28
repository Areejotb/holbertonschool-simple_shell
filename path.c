#include "shell.h"
/**
* is_path_command - check if cmd contains '/' (static)
* @cmd: command string
*
* Return: 1 if contains '/', 0 otherwise
*/
static int is_path_command(const char *cmd)
{
	return (cmd && strchr(cmd, '/') != NULL);
}

/**
* _strdup - duplicate string with malloc (static)
* @s: string to duplicate
*
* Return: malloc'd copy or NULL
*/
static char *_strdup(const char *s)
{
	char *copy;
	size_t len;

	if (!s)
		return (NULL);
	len = strlen(s) + 1;
	copy = malloc(len);
	if (!copy)
		return (NULL);
	memcpy(copy, s, len);
	return (copy);
}

/**
* _getenv - get env var value from envp (static)
* @name: variable name
* @envp: environment
*
* Return: pointer to value or NULL
*/
static char *_getenv(const char *name, char **envp)
{
	size_t len = strlen(name);
	int i;

	for (i = 0; envp && envp[i]; i++)
	{
		if (strncmp(envp[i], name, len) == 0 && envp[i][len] == '=')
			return (envp[i] + len + 1);
	}
	return (NULL);
}

/**
* resolve_path - find executable path for cmd
* @cmd: command name
* @envp: environment
*
* Return: malloc'd full path or NULL if not found
*/
char *resolve_path(const char *cmd, char **envp)
{
	char *path_env, *copy, *dir, *candidate;
	size_t len;

	if (!cmd || !*cmd)
		return (NULL);
	if (is_path_command(cmd))
		return (access(cmd, X_OK) == 0 ? _strdup(cmd) : NULL);
	path_env = _getenv("PATH", envp);
	if (!path_env)
		return (NULL);
	copy = _strdup(path_env);
	if (!copy)
		return (NULL);
	dir = strtok(copy, ":");
	while (dir)
	{
		len = strlen(dir) + strlen(cmd) + 2;
		candidate = malloc(len);
		if (candidate)
		{
			sprintf(candidate, "%s/%s", dir, cmd);
			if (access(candidate, X_OK) == 0)
			{
				free(copy);
				return (candidate);
			}
			free(candidate);
		}
		dir = strtok(NULL, ":");
	}
	free(copy);
	return (NULL);
}
