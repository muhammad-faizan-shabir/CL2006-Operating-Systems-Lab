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
    char buffer[100];
    int size;

    read(fd,&size,sizeof(int));
    read(fd,&buffer,size);
    buffer[size]='\0';
    printf("Message received from handler process: %s\n",buffer);
    for(int i=0;i<size;i++)
    {
        if((buffer[i]>='a' &&buffer[i]<='z')|(buffer[i]>='A' &&buffer[i]<='Z'))
        {
            buffer[i]=buffer[i]^32;

        }
        
    }

    write(fd,&buffer,size);
    printf("Message sent to handler process: %s\n",buffer);



    close(fd);
    return 0;
}