#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdbool.h>
#include <sys/types.h>
#include<sys/stat.h>
#include <ctype.h>
#include <pthread.h>
#include<semaphore.h>

int laps;
int lapTime;

void printTotalTime()
{
    printf("Total Time in Seconds: %d\n",laps*lapTime);
}

void my_own_signal_handler(int sig_num) // signal handler function
{
    if(sig_num==SIGCHLD)
    {
        printf("Received SIGCHLD\n");
        printTotalTime();
        exit(0);
    }
}

int main(int argc,char*argv[])
{
    signal(SIGCHLD,my_own_signal_handler); // Install signal handler for SIGCHLD

    // get the laps
    char buffer[100]="Enter Number of Laps: ";
    write(1,buffer,strlen(buffer));
    read(0,buffer,100);
    int i=0;
    for(i=0;buffer[i]!='\n';i++)
    {
    }
    buffer[i]='\0';

    laps=atoi(buffer);
    
    // get lap time
    char buffer2[100]="Enter Lap Time: ";
    write(1,buffer2,strlen(buffer2));
    read(0,buffer2,100);
    for(i=0;buffer2[i]!='\n';i++)
    {
    }
    buffer2[i]='\0';

    lapTime=atoi(buffer2);

    // call fork to make a child process
    pid_t pid=fork();

    if(pid==-1) // check if fork fails
    {
        printf("fork failed");
        exit(0);
    }
    else if (pid>0) // parent process
    {
        wait(NULL); // wait for child to terminate
    }
    else // child process
    { 
        for(int i=1;i<=laps;i++)
        {
            sleep(lapTime);
            printf("Lap: %d Completed\n",i);
        }
        exit(0);
    }
    return 0;
}