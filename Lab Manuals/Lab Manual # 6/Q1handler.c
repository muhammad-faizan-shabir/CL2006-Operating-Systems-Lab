#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<sys/wait.h>
#include<string.h>
int main(int argc,char*argv[])
{
    char*pipe_name=argv[1];
    int fd=open(pipe_name,O_RDWR);
    int size= strlen(argv[2]);
    printf("Message sent to case_changer process: %s\n",argv[2]);
    write(fd,&size,sizeof(int));
    write(fd,argv[2],size);
    
    sleep(2);
    read(fd,argv[2],size);
    printf("Message received from case_changer process: %s\n",argv[2]);


    close(fd);
    return 0;
}