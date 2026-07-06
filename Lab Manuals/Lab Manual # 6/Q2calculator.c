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
    int buffer[100];
    int size;
    int sum=0;

    read(fd,&size,sizeof(int));
    read(fd,&buffer,size);
    
    printf("Array received from handler process: ");

    for(int i=0;i<(size/sizeof(int));i++)
    {
        printf("%d ",buffer[i]);
        
    }
    printf("\n");

    for(int i=0;i<(size/sizeof(int));i++)
    {
        sum+= buffer[i];
        
    }

    write(fd,&sum,sizeof(int));
    printf("Sum sent to handler process: %d\n",sum);



    close(fd);
    return 0;
}