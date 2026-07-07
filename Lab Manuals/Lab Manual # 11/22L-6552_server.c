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
    char*ptr=NULL;
    int id=0;
    int unlink_status=0;

    id=shmget(KEY,SIZE,0); // get shared memory

    if(id<0)
    {
        printf("SHMGET failed\n");
        return 0;
    }

    ptr=shmat(id,NULL,0); // attach shared memory to program address space

    if(ptr==NULL)
    {
        printf("SHMAT failed\n");
        return 0;
    }

    printf("Data read from shared memory: %s\n",ptr); // output the contents of the shared memory

    int sum=0; // sum of the numbers
    int avg=0; // average of the numbers
    int count=0; // count of the numbers
    int num=0;  // temporary number
    char buffer[2]; 
    buffer[1]='\0';

    int i=0;
    while(ptr[i]!='\0') // Search the shared memory until the null terminator is reached
    {
        num=0;

        while(ptr[i]!=' ' && ptr[i]!='\0') // extract one number
        {
            buffer[0]=ptr[i];
            num=(num*10)+atoi(buffer);
            i++;
        }

        sum=sum+num; // update sum
        count++; // update count
        if(ptr[i]==' ')
        {
            i++;
        }
    }

    avg=sum/count; // calculate average
 
    printf("Sum = %d\n",sum); // print sum
    printf("Average = %d\n",avg); // print average
    
    unlink_status=shmdt(ptr); // detach shared memory
    
    if(unlink_status<0)
    {
        printf("SHMDT failed\n");
        return 0;
    }
    
    return 0;
}