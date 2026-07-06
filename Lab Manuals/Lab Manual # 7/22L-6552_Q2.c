#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Struct to pass arguments to the thread function
typedef struct {
    int start;
    int end;
    int *result;
} ThreadArgs;

// Function to calculate summation from start to end
void *summation(void *args) {
    ThreadArgs *arguments = (ThreadArgs *)args;
    int sum = 0;
    
    // Calculate the summation
    for (int i = arguments->start; i <= arguments->end; i++) {
        sum += i;
    }

    *(arguments->result) = sum; // Store the result

    pthread_exit(NULL);
}

int main(int argc,char* argv[]) {
    if(argc<2)
    {
        printf("Usage %s <N>\n",argv[0]);
        return 0;
    }
    int N=atoi(argv[1]);
    printf("N=%d\n",N);
    pthread_t thread;
    ThreadArgs threadArgs;
    int result = 0;

    // Set arguments for the thread
    threadArgs.start = 0;
    threadArgs.end = N;
    threadArgs.result = &result;

    // Create thread
    if (pthread_create(&thread, NULL, summation, (void *)&threadArgs) != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    // Wait for the thread to finish
    if (pthread_join(thread, NULL) != 0) {
        perror("pthread_join");
        exit(EXIT_FAILURE);
    }

    printf("Sum of integers from 0 to N=%d is: %d\n", N, result);

    return 0;
}
