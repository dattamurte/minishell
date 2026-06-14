#include "minishell.h"

NODE *head = NULL;

void insert_at_first(int pid, char *cmd)
{
    NODE *new = malloc(sizeof(NODE));

    if(new == NULL)
    {
        return;
    }

    new -> pid = pid;
    strcpy(new -> cmd, cmd);
    
    new -> state = 0;
    new -> link = head;
    head = new;
}

void delete_first()
{
    if(head == NULL)
    {
       return;
    }

    NODE *temp = head;

    head = head->link;

    free(temp);
}

void print_list()
{
    NODE *temp = head;
    
    while(temp)
    {
        //printf("%d %s %s\n", temp -> pid, temp -> state ? "Running : Stopped", temp -> cmd);
        printf("%d %s %s\n", temp->pid, temp->state ? "Running" : "Stopped", temp->cmd);
        temp = temp -> link;
    }

}

void delete_pid(int pid)
{
    NODE *temp = head;
    NODE *prev= NULL;

    while(temp)
    {
        if(temp -> pid == pid)
        {
            if(prev == NULL)
            {
                head = temp -> link;
            }

            else{
                prev -> link = temp -> link;
            }

            free(temp);
            return;
        }

        prev = temp;
        temp = temp -> link;
    }
}