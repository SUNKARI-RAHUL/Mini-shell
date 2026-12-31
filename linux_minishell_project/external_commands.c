#include "shell.h"

void extract_external_commands(char **external_commands)
{
    int fd = open("external_cmd.txt", O_RDONLY);

    if (fd == -1)
    {
        perror("open");
        return;
    }

    char data[160];
    char ch;

    int i = 0;
    int j = 0;
    ssize_t bytes;

    while ((bytes = read(fd, &ch, 1)) > 0)
    {
        if (ch != '\n')
        {
            if (i < (int)sizeof(data) - 1)
            {
                data[i++] = ch;
            }
        }
        else if (i != 0)
        {
            data[i] = '\0';

            external_commands[j] = malloc(i + 1);

            if (external_commands[j] == NULL)
            {
                perror("malloc");
                close(fd);
                return;
            }

            strcpy(external_commands[j], data);

            j++;
            i = 0;
        }
    }

    if (i > 0)
    {
        data[i] = '\0';

        external_commands[j] = malloc(i + 1);

        if (external_commands[j] != NULL)
        {
            strcpy(external_commands[j], data);
            j++;
        }
    }

    external_commands[j] = NULL;

    close(fd);
}

/* Clear allocated commands */

void commands_clear(char **commands)
{
    for (int i = 0; commands[i] != NULL; i++)
    {
        free(commands[i]);
        commands[i] = NULL;
    }
}

/* Execute external commands */

void execute_external_commands(char *input_string)
{
    char *cmd[50];

    int i = 0;
    int pipe = 0;

    char *c;

    c = strtok(input_string, " ");

    while (c != NULL)
    {
        if (strcmp(c, "|") == 0)
        {
            pipe = 1;
        }

        cmd[i] = malloc(strlen(c) + 1);

        if (cmd[i] != NULL)
        {
            strcpy(cmd[i], c);
            i++;
        }
        else
        {
            perror("malloc");
            commands_clear(cmd);
            return;
        }

        c = strtok(NULL, " ");
    }

    cmd[i] = NULL;

    if (pipe == 0)
    {
        execvp(cmd[0], cmd);

        perror("execvp");
        commands_clear(cmd);
    }
    else
    {
        execute_multi_pipe(i, cmd);

        commands_clear(cmd);
    }
}

/* Execute multiple pipes */

void execute_multi_pipe(int count, char *cmd[])
{
    int cmd_pos[count];

    cmd_pos[0] = 0;

    int cmd_count = 1;

    if (validation(count, cmd, cmd_pos, &cmd_count) == -1)
    {
        printf("Usage: <command1> '|' <command2> '|' <command3> etc\n");
        return;
    }

    for (int i = 0; i < cmd_count; i++)
    {
        int status, ret;
        int fd[2];

        if (pipe(fd) == -1)
        {
            perror("pipe");
            return;
        }

        int pid = fork();

        switch (pid)
        {
            case -1:
                perror("fork");
                return;

            case 0:
            {
                if (i != (cmd_count - 1))
                {
                    close(fd[0]);
                    dup2(fd[1], STDOUT_FILENO);
                    close(fd[1]);
                }

                if (execvp(cmd[cmd_pos[i]], cmd + cmd_pos[i]) == -1)
                {
                    perror("execvp");
                    exit(1);
                }

                exit(0);
            }

            default:
            {
                if (i != (cmd_count - 1))
                {
                    close(fd[1]);
                    dup2(fd[0], STDIN_FILENO);
                    close(fd[0]);
                }

                do
                {
                    ret = waitpid(pid, &status, 0);
                }
                while (ret == -1 && errno == EINTR);
            }
            break;
        }
    }
}

/* Validate pipe commands */

int validation(int argc, char *argv[], int *cmd_pos, int *count)
{
    signal(SIGSEGV, signal_handler);

    int i = 0;

    while (i != argc)
    {
        if (strcmp(argv[i], "|") == 0)
        {
            free(argv[i]);
            argv[i] = NULL;

            cmd_pos[*count] = i + 1;

            (*count)++;
        }

        i++;
    }

    if (cmd_pos[*count - 1] < argc &&
        argv[cmd_pos[*count - 1]] != NULL)
    {
        return 0;
    }
    else
    {
        return -1;
    }
}

