#include "minishell.h"

extern char prompt_str[];
extern char input_str[100];
int pid2 = 0;
int child_pid = 0;
int status;

char *external_commands[154];

void signal_handler(int signum)
{
   if(signum == SIGINT)
   {
      if(pid2 == 0)
      {
          printf(ANSI_COLOR_GREEN "\n%s" ANSI_COLOR_RESET, prompt_str);
          fflush(stdout);
      }
     
   }
 
   else if(signum == SIGTSTP)
  {
     if(pid2 == 0)
     {
         printf(ANSI_COLOR_GREEN "\n%s" ANSI_COLOR_RESET,prompt_str);
         fflush(stdout);
     }
   }

   else if(signum == SIGCHLD)
   {
      //clear the resources 

      int status1;
      int pid;

      while((pid = waitpid(-1, &status1, WNOHANG)) > 0)
      {
         if(head != NULL && head -> pid == pid)
         {
            delete_pid(pid);
         }
      }
   }

}


void scan_input(char *prompt_str, char *input_str)
{
    extract_external_commands(external_commands);
    
    signal(SIGINT, signal_handler);
    signal(SIGCHLD, signal_handler);
    signal(SIGTSTP, signal_handler);

    while(1)
    {
       printf(ANSI_COLOR_GREEN "%s" ANSI_COLOR_RESET, prompt_str);

       fgets(input_str, MAX_INPUT, stdin);
       input_str[strcspn(input_str, "\n")] = '\0';
      
      

       if(is_empty(input_str))
       {
         continue;
       }

       //check PS1 is available or not*/

       if(strncmp(input_str, "PS1=", 4) == 0 && input_str[4] != ' ' && input_str[4] != '\0')
       {
               
           // -> check the input_str[4] is space or not
           // -> no space*/
            strcpy(prompt_str, input_str + 4);
             continue;
       }
       
       else
       {
           /*if it is false*/
           char *cmd = get_command(input_str);
       
           int ret = check_command_type(cmd);

           if(ret == BUILTIN)
           {
               //excute internal commands
               execute_internal_commands(input_str);
           }

           else if(ret == EXTERNAL)
           {
              pid2 = fork();
              
              if(pid2 < 0)
              {
                 perror("fork");
              }

              else if(pid2 == 0)
              {
                 //child
                  signal(SIGINT, SIG_DFL);
                  signal(SIGTSTP, SIG_DFL);

                  execute_external_commands(input_str);

                  exit(0);
              }

             else 
              {
               //parent
                  waitpid(pid2, &status, WUNTRACED);

                  if(WIFSTOPPED(status))
                  {
                     insert_at_first(pid2, input_str);
                     child_pid = pid2;

                     printf("\n[%d]+ stopped %s\n", pid2, input_str);

                  }
                  pid2 = 0;
              }
            
           }

           else
           {
              printf("Error: No command found\n");
           }

       }
    }
}


int is_empty(char *input_str)
{
   int i = 0;
   while(input_str[i])
   {
      if(input_str[i] != ' ' && input_str[i] != '\t')
      {
         return 0;
      }

      i++;
   }

   return 1;
}