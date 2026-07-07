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

int x=0;
sem_t semaphore;
int Arr[100]={0};

void *worker(void * arg)
{
    int threadNum= *((int*)arg);
    for(int i=0;i<10;i++)
    {
        sem_wait(&semaphore);
        Arr[x]=threadNum;
        x++;
        sem_post(&semaphore);
    }
}

int main(int argc,char*argv[])
{
    sem_init(&semaphore,0,1);
    
    int threadNum[10]={0};
    pthread_t threadIds[10];

    for(int i=0;i<10;i++)
    {
        threadNum[i]=i+1;
        pthread_create(&threadIds[i],NULL,worker,&threadNum[i]);
    }

    for(int i=0;i<10;i++)
    {
        pthread_join(threadIds[i],NULL);
    }

    int sum=0;

    for(int i=0;i<100;i++)
    {
        sum+=Arr[i];

    }
    printf("The final value of x: %d\n",x);

    printf("The sum of the array is: %d\n",sum);

    sem_destroy(&semaphore);
    return 0;
}