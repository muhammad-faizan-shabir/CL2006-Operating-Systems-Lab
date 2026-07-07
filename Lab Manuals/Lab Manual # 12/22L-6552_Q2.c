#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include<pthread.h>

void* worker(void *param) // thread function to replace integers with spaces
{
    char*ptr=(char*)param; // cast the parameter to character pointer
 
    char *temp=ptr; // temporary pointer to loop over the file
    while(temp<ptr+50) // loop over 50 characters starting from the temp pointer
    {
        if(((*temp)>='0') && ((*temp)<='9') ) // replace an integer with a space
        {
            (*temp)= ' ';
        }
        temp++;
    }

    pthread_exit(0); 
}

int main(int argc, char *argv[]) 
{
    if(argc!=2) // check for the required number of parameters
    {
        printf("Error! exactyl one parameter needed: fileName\n");
        return 0;
    }

    int fd = open(argv[1],O_RDWR); // open the file
     if(fd<0)
    {
        printf("Erro! file not opened\n");
        return 0;
    }

    char *map = (char*)mmap(NULL, 101, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0); // mapping the file to process's address space
    if (map == MAP_FAILED) 
    {
        perror("mmap");
        close(fd);
        return 0;
    }

    printf("Original file contents:\n%s",map); // print original contents of the file
    printf("-----------------------\n");

    char*ptr=map; // ptr points to the first character of the file in the memory
    pthread_t threadID1;
    pthread_create(&threadID1,NULL,worker,(void*)ptr); // create the first thread and pass starting address of the file

    ptr=ptr+50; // move the pointer 50 positions ahead
    pthread_t threadID2;
    pthread_create(&threadID2,NULL,worker,(void*)ptr); // create the second thread and pass the address of the 50th character in the file

    pthread_join(threadID1,NULL); // wait for thread 1
    pthread_join(threadID2,NULL); // wait for thread 2

    printf("Modified file contents:\n%s\n",map); // print the modified contents of the file

    if (munmap(map, 100) == -1) 
    {
        perror("munmap");
        close(fd);
        return 0;
    }

    close(fd); // close the file

    return 0;
}
