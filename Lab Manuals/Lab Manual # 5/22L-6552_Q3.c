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
    const char* source=argv[1];
    const char* destination=argv[2];
    int size;

    char sendBuffer[1000];
    char receiveBuffer[1000];

    int fd[2];
    pipe(fd);
    pid_t pid= fork();

    if(pid==0)
    {
        close(fd[1]);
        int f= open(destination,O_RDWR);
        if(f==-1)
        {
            printf("Destination file not opening!\n");
        }
        read(fd[0],&size,4);
        
        sleep(2);
        read(fd[0],receiveBuffer,size);
        
        write(f,receiveBuffer,size);

        printf("[Child ID: %d] - Size of content to receive: %d\n",getpid(),size);
        printf("[Child ID: %d] - Content received : %s\n",getpid(),receiveBuffer);
        exit(0);

    }
    else
    {
        close(fd[0]);
        int f= open(source,O_RDONLY);
        if(f==-1)
        {
            printf("Source file not opening\n");
        }
        read(f,sendBuffer,1000);
        size = strlen(sendBuffer);
        printf("[Parent ID: %d] - Size of content to send: %d\n",getpid(),size);

        printf("[Parent ID: %d] - Content to send: %s\n",getpid(),sendBuffer);
        
        
        write(fd[1],&size,4);
        sleep(2);
        write(fd[1],sendBuffer,size);

    }
    
    return 0;
}