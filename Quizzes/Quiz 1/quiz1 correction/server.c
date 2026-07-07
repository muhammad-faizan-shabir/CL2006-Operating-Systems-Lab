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

    int file2=open(argv[2],O_RDONLY);

    if(file2==-1)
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

    int pc21[2];
    int pc22[2];

    int pc11[2];
    int pc12[2];

    int c1c21[2];
    int c1c22[2];

    pipe(pc21);
    pipe(pc22);
    pipe(pc11);
    pipe(pc12);
    pipe(c1c21);
    pipe(c1c22);

    pid_t pid1=fork();

    if(pid1==-1)
    {
        printf("Error! fork failed server child 1\n");
        return 0;
    }
    else if(pid1==0)
    {
        char buffer[1000];
        int size;
        read(Npipe,&size,sizeof(int)); // read size of data
        read(Npipe,buffer,size); // read data
        buffer[size]='\0';
        int length;
        read(pc11[0],&length,sizeof(int)); // read length
        write(c1c21[1],&length,sizeof(int)); // write size of data
        //buffer[length]='\0';
        //printf("%d %s",length,buffer);
        write(c1c21[1],buffer,length); // write data 
        int signal;
        read(c1c22[0],&signal,sizeof(int)); // read signal

    }
    else
    {
        pid_t pid2=fork();
        if(pid2==-1)
        {
            printf("Error! fork failed server child 2\n");
            return 0;
        }
        else if(pid2==0)
        {
            char buffer[1000];
            int length;
            read(c1c21[0],&length,sizeof(int)); // read size of data
            read(c1c21[0],buffer,length); // read data
            int signal=1;
            write(c1c22[1],&signal,sizeof(int)); // write signal

            int size;
            read(pc21[0],&size,sizeof(int)); // read size of data
            read(pc21[0],&buffer[length],size); // read data 
            buffer[length+size]='\0';

            int grandSize=length+size; 
            write(pc22[1],&grandSize,sizeof(int)); // write size of data
            write(pc22[1],buffer,grandSize); // write data
            

            printf("Data appended\n");

        }
        else
        {
            char buffer[1000];
            int size;
            int i;
            for(i=0;read(file2,&buffer[i],sizeof(char))>0;i++) // read data from file 2
            {

            }
            size=i-1;
            buffer[size]='\0';
            write(pc11[1],&size,sizeof(int)); // send size of data to child1
            write(pc21[1],&size,sizeof(int)); // send size of data to child2

            write(pc21[1],buffer,size); // send data to child 2
            wait(NULL);
            wait(NULL);

            read(pc22[0],&size,sizeof(int)); // read size of data
            read(pc22[0],buffer,size); // read data
            buffer[size]='\0';

            write(Npipe,&size,sizeof(int)); // write size of data
            write(Npipe,buffer,size); // write data


        }
    }
    close(file2);
    close(Npipe);
    return 0;
}