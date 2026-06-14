#include "minishell.h"

char prompt_str[] = "minishell$:";
char input_str[100];
char *shell_path;

int main(int argc, char *argv[])
{
    system("clear");
    shell_path = argv[0];
    scan_input(prompt_str, input_str);
}