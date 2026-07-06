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

    pid_t myid=getpid();
    printf("heloo [ID= %d]\n",myid);

    pid_t Cmsg;
    read(fd,&Cmsg,sizeof(int));

    printf("Child Sent: %d\n",Cmsg);
    myid=6552;

    write(fd,&myid,sizeof(int));
    close(fd);
    return 0;
}