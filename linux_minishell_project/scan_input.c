#include  <stdio.h>
#include "shell.h"

int pid;
//int status;
//char *prompt;
/* SLL structure */

typedef struct input
{
    int pd;
    char cmd[25];
    struct input *link;
} Slist;

Slist *head = NULL;

/* Insert stopped process */

void insert_first(int pid, char *cmd)
{
    Slist *new = malloc(sizeof(Slist));

    if (new == NULL)
        return;

    new->pd = pid;
    strcpy(new->cmd, cmd);

    new->link = head;
    head = new;
}

/* Signal handler */

void signal_handler(int signum)
{
    if (signum == SIGINT)
    {
        if (pid == 0)
        {
            printf("\n%s", prompt);
            fflush(stdout);
        }
    }

    else if (signum == SIGTSTP)
    {
        if (pid == 0)
        {
            printf("\n%s", prompt);
            fflush(stdout);
        }
        else
        {
            kill(pid, SIGTSTP);
        }
    }
}

/* Display stopped processes */

void print_list()
{
    Slist *temp = head;

    if (head == NULL)
    {
        printf("No stopped processes\n");
        return;
    }

    while (temp != NULL)
    {
        printf("%d  %s\n", temp->pd, temp->cmd);
        temp = temp->link;
    }
}

/* Scan input */

void scan_input(char *prompt, char *input_str)
{
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);

    while (1)
    {
        printf("%s", prompt);

        scanf(" %[^\n]", input_str);

        /* Check ps1 */

        if (strncmp(input_str, "ps1=", 4) == 0)
        {
            if (input_str[4] != ' ')
            {
                strcpy(prompt, input_str + 4);
            }
            else
            {
                printf("Error\n");
            }
        }

        else
        {
            char *com = get_command(input_str);

            int ret = check_command_type(com);

            if (ret == BUILTIN)
            {
                /* Execute internal commands */

                execute_internal_commands(input_str);
            }

            else
            {
                printf("Command not found\n");
            }
        }
    }
}
