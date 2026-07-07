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

int main(int argc,char*argv[])
{
    if(argc!=3)
    {
        printf("Error! name pipe and file name is required as command line arguument\n");
        return 0;
    }

    int file1=open(argv[2],O_RDONLY);

    if(file1==-1)
    {
        printf("Error! file not opening\n");
        return 0;

    }

    int Npipe=open(argv[1],O_RDWR);

    if(Npipe==-1)
    {
        printf("Error! named pipe not opening\n");
        return 0;
    }

    int pipe1[2];
    int pipe2[2];

    pipe(pipe1);
    pipe(pipe2);

    pid_t pid= fork();

    if(pid==-1)
    {
        printf("Error! Fork failed client\n");
        return 0;
    }
    else if(pid>0)
    {
        char buffer[1000];
        int size;
        int i;
        for(i=0;read(file1,&buffer[i],sizeof(char))>0;i++) // read contents of file1
        {
        
        }
        size=i-1;
        buffer[size]='\0';

        write(Npipe,&size,sizeof(int)); // write size of data to named pipe
        write(Npipe,buffer,size); // write data to named pipe

        sleep(5); // parent sleeps
        int id=getpid();
        write(pipe1[1],&id,sizeof(int)); // send id to child
        int signal=1;
        write(pipe1[1],&signal,sizeof(int)); // send signal to child
        wait(NULL); // wait for child


        read(pipe2[0],&size,sizeof(int)); // read size from pipe
        read(pipe2[0],buffer,size); // read data from pipe
        buffer[size]='\0';
        printf("Data recieved by client parent: %s\n",buffer); // print data 
        



    }
    else
    {
        
        int id;
        read(pipe1[0],&id,sizeof(int)); // read parent id
        int signal;
        read(pipe1[0],&signal,sizeof(int)); // read signal

        int size;
        read(Npipe,&size,sizeof(int)); // read size from named pipe
        char buffer[1000];
        read(Npipe,buffer,size); // read data from named pipe
        buffer[size]='\0';

        for(int i=0;i<size;i++) // modify data
        {
            if(buffer[i]==',' || buffer[i]=='.')
            {
                buffer[i]=' ';
            }
        }

        printf("For parent(%d) request, all parts removed\n",id);
        write(pipe2[1],&size,sizeof(int)); // write size of data to pipe
        write(pipe2[1],buffer,size); // write data to pipe


    }
    close(file1);
    close(Npipe);
    return 0;
}