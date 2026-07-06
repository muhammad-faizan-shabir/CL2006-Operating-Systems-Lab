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
    int arr[5]={1,5,7,2,15};
    int size= sizeof(int)*5;
    int sum=0;
    printf("Array sent to calculator process: ");
    for(int i=0;i<5;i++)
    {
        printf("%d ",arr[i]);
    }
    printf("\n");
    write(fd,&size,sizeof(int));
    write(fd,arr,size);
    
    sleep(2);
    
    read(fd,&sum,4);
    printf("Sum received from calculator process: %d\n",sum);


    close(fd);
    return 0;
}