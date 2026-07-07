#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>


typedef struct
{
    int num;
} class;

int *x=9;

void * worker(void *param)
{
    class * obj= (class*)param;
    (*obj).num=10;

    

    pthread_exit((void*)(*obj).num);
}


int main(int argc,char*argv[])
{
    pthread_t id;

    class obj;
    
    
    obj.num=3;
    printf("Before thread runs : %d\n",obj.num);

    pthread_create(&id,NULL,worker,&obj);

    int * ret;

    pthread_join(id,&ret);

    printf("After thread runs: %d ret:%d \n",obj.num,ret);

    


   




    return 0;
}