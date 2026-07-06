#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<sys/wait.h>
#include<fcntl.h>
#include<string.h>

int main(int argc,char *argv[])
{
    char*pipe_name=argv[1];
    int fd=open(pipe_name,O_RDWR);

    pid_t myid=getpid();
    printf("This is Child [ID= %d]\n",myid);

    write(fd,&myid,sizeof(int));
    //sleep(3);

    pid_t Pmsg;
    read(fd,&Pmsg,sizeof(int));
    printf("Parent: %d\n",Pmsg);
    close(fd);
    return 0;
}