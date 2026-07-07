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

int main(int argc,char*argv[])
{
    int fd = open("file",O_WRONLY|O_TRUNC);
    if(fd==-1)
    {
        printf("Error\n");
    }

    //char * name="faizan";

    //write(fd,name,6);
    return 0;
}