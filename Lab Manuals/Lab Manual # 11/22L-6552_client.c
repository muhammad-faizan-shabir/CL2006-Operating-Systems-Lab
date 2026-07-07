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
#include<sys/shm.h>
#include<sys/ipc.h>
#include<sys/types.h>
#define KEY 99999
#define SIZE 4096

int main(int argc,char*argv[])
{
    if(argc!=2)
    {
        printf("Error! Exactly one parameter is required which is the file name\n");
        return 0;
    }
    
    int fd=open(argv[1],O_RDWR | O_CREAT,0666); // open the file number.txt
    
    if(fd<0)
    {
        printf("Error! File not opened");
        return 0;
    }

    char*ptr=NULL;
    int id=0;
    int unlink_status=0;

    id=shmget(KEY,SIZE,0666 | IPC_CREAT); // get shared memory
    
    if(id<0)
    {
        printf("SHMGET failed\n");
        return 0;
    }
    else
    {
        printf("ID = %d\n",KEY);
    }

    ptr=shmat(id,NULL,0); // attach shared memory to program address space
    
    if(ptr==NULL)
    {
        printf("SHMAT failed\n");
        return 0;
    }
    
    int i=0;
    while(read(fd,&(ptr[i]),1)>0) // read data into the shared memory from the file number.txt
    {
        i++;
    }
    ptr[i-1]='\0'; // add null terminated at the end of the string

    printf("Data written to shared memory: %s\n",ptr); // output the contents of the shared memory

    sleep(10);

    unlink_status=shmdt(ptr); // detach shared memory

    if(unlink_status<0)
    {
        printf("SHMDT failed\n");
        return 0;
    }

    shmctl(KEY,IPC_RMID,NULL); // delete shared memory

    close(fd); // close the file

    return 0;
}