#include<unistd.h>
#include<fcntl.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<stdio.h>
#include<sys/wait.h>
#include<stdlib.h>
#include <ctype.h>

#include<string.h>
int main(int argc, char *argv[])
{
    char *message="Winter is coming.";
    int size= strlen(message)+1;
    char receive[size];

    
    int fd[2];

    pipe(fd);
    pid_t pid= fork();

    if(pid==0)
    {
        read(fd[0],receive,size);
        printf("Child Process [ID: %d]\n",getpid());
        printf("Original String: %s\n",receive);

        for(int i=0;receive[i]!='\0';i++)
        {
            if((receive[i]>='a')&&(receive[i]<='z'))
            {
                receive[i]=receive[i]-32;
                
            }
            else if(receive[i]>='A'&&receive[i]<='Z')
            {
                receive[i]=receive[i]+32;
            }
        }


        printf("Modified String: %s\n",receive);
        exit(0);




    }
    else
    {
        printf("Parent Process [ID: %d]\n",getpid());
        write(fd[1],message,size);
        wait(NULL);

    }

    
    return 0;
}