#include<pthread.h>
#include<stdio.h>
#include<stdlib.h>

void * worker(void * params)
{
    int * numbers=(int*)params;
    numbers[0]+=10;
    numbers[1]+=10;

    printf("New Thread-\t Value[0] = %d Value[1] = %d \n",numbers[0],numbers[1]);
    pthread_exit(numbers);
}

int main()
{
    int values[]={10,20};
    pthread_t threadID;

    pthread_create(&threadID,NULL,worker,(void*)values);

    int* updated_values;
    pthread_join(threadID,(void **)&updated_values);

    printf("Main Thread -\t Value[0] = %d Value[1] = %d\n",updated_values[0],updated_values[1]);
    return 0;
}