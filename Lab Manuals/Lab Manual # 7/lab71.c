#include<pthread.h>
#include<stdio.h>
#include<stdlib.h>

int var=0;

void * worker(void* param)
{
    var= *((int*)param);
    pthread_exit(0);
}

int main()
{
    printf("[Before Thread Execution] Var = %d\n",var);
    int value=10;
    pthread_t threadID;
    pthread_create(&threadID,NULL,worker,(void*)&value);

    pthread_join(threadID,NULL);
    printf("After Thread execution var =%d\n",var);
    return 0;
}
