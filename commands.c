#include "minishell.h"

extern   char *external_commands[154];
extern int status;
extern int child_pid;
extern NODE *head;
extern char *shell_path;

/*built in commands*/
char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "jobs", "fg", "bg", "pushd", "popd", "dirs", "let", "eval",
						"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
						"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};

char *get_command(char *input_str)
{
	//fetching only the first word(command)
    static char cmd[MAX_INPUT];
	int i =0;
	while(input_str[i] && input_str[i] != ' ' && input_str[i] != '\0')
	{
         cmd[i] = input_str[i];
		 i++;
	}
	
	cmd[i] = '\0';

	return cmd;
}

int check_command_type(char *command)
{
    //compare cmd[] array with builtins[][]
	int i = 0;
	while(builtins[i] != NULL)
	{
		if(strcmp(command, builtins[i]) == 0)
		{
			return BUILTIN;
		}

		i++;
	}

	//compare cmd[] array with external_commands[]

	int j = 0;
	while(external_commands[j] != NULL)
	{
		if(strcmp(command, external_commands[j]) == 0)
		{
			return EXTERNAL;
		}

		j++;
	}

	   return NO_COMMAND;
}



void execute_internal_commands(char *input_str)
{
	//checking the input_str is exit or not(strcmp)

	if(strcmp(input_str, "exit") == 0)
	{
		exit(0);
	}

    //checking the input_str is pwd or not
	else if(strcmp(input_str, "pwd") == 0)
	{
		char buff[100];

		if(getcwd(buff, sizeof(buff)) != NULL)
		{
			printf("%s\n", buff);
		}

		else
		{
			perror("getcwd");
		}
	}

	//checking the input_str is cd or not(strncmp)
	
	else if(strncmp(input_str, "cd", 2) == 0)
	{
		if(strlen(input_str) <= 3)
		{
			char *home = getenv("HOME");

			if(chdir(home) != 0)
			{
				perror("cd");
			}
		}

		else
		{
			if(chdir(input_str + 3) != 0)
			{
				perror("cd");
			}
		}
	}

	//check the input_str is echo or not
	else if(strncmp(input_str, "echo", 4) == 0)
	{
		echo(input_str);
	}
	 
	// help
	else if(strcmp(input_str, "help") == 0)
	{
		printf("Built-in Commands:\n");
        printf("cd\n");
        printf("pwd\n");
        printf("echo\n");
        printf("exit\n");
        printf("help\n");
		printf("printf\n");
 	
	}

   //printf
	else if(strncmp(input_str, "printf", 7) == 0)
	{
		printf("%s", input_str + 7);
	}
    
	//checking if the input_str is jpobs or not
	else if(strcmp(input_str, "jobs") == 0)
	{
		print_list();
	}

	//checking the input_str is fg or not
	else if(strcmp(input_str, "fg") == 0)
	{
		if(head == NULL)
		{
			printf("fg: no jobs\n");
			return;
		}
		child_pid = head -> pid;

		kill(child_pid, SIGCONT);

		waitpid(child_pid, &status, WUNTRACED);

		if(WIFEXITED(status))     
		{
           delete_first();
        }
	}

	//checking if the input_str is bg or not
	else if(strcmp(input_str, "bg") == 0)
	{
		if(head == NULL)
		{
			printf("bg: no jobs\n");
			return;
		}

		child_pid = head -> pid;
        head -> state = 1;
		kill(child_pid, SIGCONT);
        
		printf("[%d] Running\n", child_pid);
	}
}

void echo(char *input_str)
{
	//echo $?
	if(strcmp(input_str, "echo $?")==0)
	{
		if(WIFEXITED(status))
		printf("%d\n", WEXITSTATUS(status));
	}
    
	//echo $$
	else if(strcmp(input_str, "echo $$") == 0)
	{
		printf("%d\n", getpid());
	}
    
	//echo $SHELL
	else if(strcmp(input_str, "echo $SHELL") == 0)
	{
		/*char *shell = getenv("SHELL");

		if(shell != NULL)
		{
			printf("%s\n", shell);
		}*/

		printf("%s\n", shell_path);

	}
   
	//echo ""
	else if(strncmp(input_str, "echo ", 5) == 0)
	{
		printf("%s\n", input_str + 5);
	}
    
	//eccho
	else if(strcmp(input_str, "echo") == 0)
	{
		printf("\n");
	}

}



void extract_external_commands(char **external_commands)
{
    //open external.txt file and read the commands till \n
	int fd = open("external.txt", O_RDONLY);
	if(fd < 0)
	    return;

    char buffer[256];
	int i= 0;
    char c;
	int idx = 0;

	while(read(fd, &c, 1) == 1)
	{
         if(c == '\n')
		 {
			if(i > 0)
			{
				buffer[i] = '\0';

				external_commands[idx] = malloc(i+1);

				if(!external_commands[idx])
				{
					close(fd);
					return;
				}

				int k =0;
				while(k <= i)
				{
					external_commands[idx][k] = buffer[k];
					k++;
				}

				idx++;
				i=0;
			}
		 }

         else
		 {
              buffer[i++] = c;
		 }
		 
	}

     //handle last line (if no newline at EOF)

	 if(i > 0)
	 {
		  buffer[i] = '\0';

		  external_commands[idx] = malloc(i + 1);

		  int k = 0;

		  while(k <= i)
		  {
			external_commands[idx][k] = buffer[k];
			k++; 
		  }

		  idx++;
	 }

    external_commands[idx] = NULL;

	close(fd);
}

void execute_external_commands(char *input_str)
{
	char *cmds[10];

    int pipe_flag = 0;
    int i = 0;

	while(input_str[i])
	{
		if(input_str[i] == '|')
		{
			pipe_flag = 1;
			break;
		}
		i++;
	}

    //pipes 
	if(pipe_flag)
	{

        int count = split_by_pipe(input_str, cmds);

		int prev_fd = -1;
        
		for(int i = 0; i< count; i++)
        {
            int fd[2];
            
			/*create pipe except for last command*/
			if(i != count - 1)
			{
				if(pipe(fd) == -1)
				{
					perror("pipe");
					return;
				}
			}

			int pid = fork();
             
			if(pid < 0)
			{
				perror("fork");
				return;
			}

			if(pid == 0)
			{
				/*input from previous pipe*/
				if(prev_fd != -1)
				{
					dup2(prev_fd, 0);
					close(prev_fd);
				}
                
				/*output to next pipe*/
				if(i != count -1)
				{
					close(fd[0]);

					dup2(fd[1], 1);

					close(fd[1]);
				}

				char *argv[20];

				build_argv(cmds[i], argv);

				execvp(argv[0], argv);

				perror("execvp");
				exit(1);
			}
             
			/*parent*/

			if(prev_fd != -1)
			{
				close(prev_fd);
			}

			if(i != count - 1)
			{
				close(fd[1]);
				prev_fd = fd[0];
			}
        }


        if(prev_fd != -1)
        {
            close(prev_fd);
        }

		for(int i=0; i<count; i++)
		{
			wait(NULL);
		}

	}
    
	/*NORMAL COMMAND*/
	
	else
	{

	   char *argv[20];

       build_argv(input_str, argv);

       execvp(argv[0], argv);

       perror("execvp");

       exit(1);

	}
	 
}

int split_by_pipe(char *input_str, char *cmd[10])
{
    int i =0;

	char *token = strtok(input_str, "|");

	while(token != NULL)
	{
		while(*token == ' ') //remove the leading spaces 
		{
		     token++;
		}

		trim(token);

		cmd[i++] = token;
		token = strtok(NULL, "|");
	}

	cmd[i] = NULL;
	return i;
}

void build_argv(char *input_str, char *argv[])
{
    int i = 0;

	char *token = strtok(input_str, " ");

	while(token != NULL)
	{
		argv[i++] = token;
		token = strtok(NULL, " ");
	}

	argv[i] = NULL;
}

void trim(char *str)
{
    int len = strlen(str);

    while (len > 0 &&
          (str[len - 1] == ' ' ||
           str[len - 1] == '\t'))
    {
        str[len - 1] = '\0';
        len--;
    }
}