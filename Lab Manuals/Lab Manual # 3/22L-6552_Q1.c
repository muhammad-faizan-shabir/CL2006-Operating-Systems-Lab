#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include<sys/wait.h>
#include<string.h>
int main(int argc, char *argv[])
{
    pid_t pid1= fork();
    
    if(pid1==0)
    {
        printf("Inside Child Process 1\n");
        printf("The original array: %s\n",argv[1]);
        
        int size= strlen(argv[1]);
        printf("Array size: %d\n",size);
        printf("Calling exec from Child Process 1\n");

        char*binaryPath ="removeSpecialCharacters";
        char*args[]={binaryPath,argv[1],NULL};
        execv (binaryPath,args);
    }
    else
    {
        wait(NULL);
        pid_t pid2=fork();

        if(pid2==0)
        {
            printf("Inside Child Process 2\n");
            printf("The PID of Child Process 2: %d\n",getpid());
            return 0;

        }
        else
        {
            wait(NULL);
            printf("Parent terminating now!\n");
        }
    }
    
    return 0;
}
