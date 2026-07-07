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
#include <time.h> 

void*worker(void * param)
{
    int * ptr=(int*)param;
    
    int x=(rand() % 10) +1;
    *ptr= *ptr + x;

    pthread_exit((void*)x); 

}


int main(int argc,char*argv[])
{
   srand(time(0)); 
    int var=0;
    int *res;

    pthread_t threadID;
    pthread_create(&threadID,NULL,worker,&var);
    pthread_join(threadID,&res);
    printf("Result 1: %d\n",(int)(void*)res);



    

    pthread_create(&threadID,NULL,worker,&var);
    pthread_join(threadID,&res);
    printf("Result 2: %d\n",(int)(void*)res);
    
    pthread_create(&threadID,NULL,worker,&var);
    pthread_join(threadID,&res);
    printf("Result 3: %d\n",(int)(void*)res);
    
    pthread_create(&threadID,NULL,worker,&var);
    pthread_join(threadID,&res);
    printf("Result 4: %d\n",(int)(void*)res);
    
    pthread_create(&threadID,NULL,worker,&var);
    pthread_join(threadID,&res);
    printf("Result 5: %d\n",(int)(void*)res);


    printf("Sum: %d\n",var);
    








    return 0;
}