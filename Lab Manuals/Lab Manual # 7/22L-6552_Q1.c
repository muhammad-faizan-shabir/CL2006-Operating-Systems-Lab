#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

// Function to be executed by each thread
void *thread_worker(void *arg) {
    pthread_t tid = pthread_self(); // Get thread ID
    pid_t pid = getpid(); // Get process ID

    printf("Thread ID: %lu, Process ID: %d\n", tid, pid);
    pthread_exit(NULL);
}

int main(int argc,char *argv[]) 
{
    if(argc<2)
    {
        printf("Usage: %s <N>\n",argv[0]);
        return 0;
    }
    int NUM_THREADS = atoi(argv[1]);
    printf("N=%d\n",NUM_THREADS);
    pthread_t threadID;
    int i;

    // Create threads
    for (i = 0; i <= NUM_THREADS; i++) {
        if (pthread_create(&threadID, NULL, thread_worker, NULL) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }
    return 0;
}
