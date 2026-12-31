#include "shell.h"

char *builtins[] = {
    "echo", "printf", "read", "cd", "pwd",
    "pushd", "popd", "dirs", "let", "eval",
    "set", "unset", "export", "declare",
    "typeset", "readonly", "getopts", "source",
    "exit", "exec", "shopt", "caller", "true",
    "type", "hash", "bind", "help", NULL
};

char *get_command(char *input_string)
{
    /* Check only the first word */

    char *cmd = malloc(strlen(input_string) + 1);

    if (cmd == NULL)
        return NULL;

    int i = 0;

    while (input_string[i] != ' ' &&
           input_string[i] != '\0' &&
           input_string[i] != '|')
    {
        cmd[i] = input_string[i];
        i++;
    }

    cmd[i] = '\0';

    return cmd;
}

int check_command_type(char *cmd)
{
    int i = 0;

    /* Compare with builtin commands */

    while (builtins[i] != NULL)
    {
        if (strcmp(cmd, builtins[i]) == 0)
        {
            return BUILTIN;
        }

        i++;
    }

    /* Compare with external commands */

    i = 0;

    while (external_commands[i] != NULL)
    {
        if (strcmp(cmd, external_commands[i]) == 0)
        {
            return EXTERNAL;
        }

        i++;
    }

    return NO_COMMAND;
}

void execute_internal_commands(char *input_str)
{
    /* cd */

    if (strncmp(input_str, "cd ", 3) == 0)
    {
        if (chdir(input_str + 3) == -1)
            perror("cd");
    }

    /* pwd */

    else if (strcmp(input_str, "pwd") == 0)
    {
        char buff[1024];

        if (getcwd(buff, sizeof(buff)) != NULL)
            printf("%s\n", buff);
        else
            perror("getcwd");
    }

    /* exit */

    else if (strcmp(input_str, "exit") == 0)
    {
        exit(0);
    }

    /* echo $$ */

    else if (strcmp(input_str, "echo $$") == 0)
    {
        printf("%d\n", getpid());
    }

    /* echo $? */

    else if (strcmp(input_str, "echo $?") == 0)
 {

        printf("%d\n",WIFEXITED(status) ? WEXITSTATUS(status) : status);
    }

    /* echo $SHELL */

    else if (strcmp(input_str, "echo $SHELL") == 0)
    {
        char *shell = getenv("SHELL");

        if (shell != NULL)
            printf("%s\n", shell);
    }
}

