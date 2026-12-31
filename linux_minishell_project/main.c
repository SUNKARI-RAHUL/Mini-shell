#include "shell.h"

    char prompt[50] = "minishell$";
    char *external_commands[152];
    int status;

int main()
{
  
    system("clear");
    char input[25];

    scan_input(prompt,input);
    
    return 0;
}
