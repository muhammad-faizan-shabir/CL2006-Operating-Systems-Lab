#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdint.h>
#define MAX_SERIES_LENGTH 100

typedef struct {
    int *series;
    int length;
} SeriesData;

void *fibonacciGenerator(void *args) {
    SeriesData *data = (SeriesData *)args;
    int n = data->series[0];
    int fib[MAX_SERIES_LENGTH];
    
    fib[0] = 0;
    fib[1] = 1;
    int i;
    for (i = 2; i < n; i++) {
        fib[i] = fib[i-1] + fib[i-2];
    }
    data->length = n;
    for (i = 0; i < n; i++) {
        data->series[i] = fib[i];
    }
    pthread_exit(NULL);
}

void *countEvenNumbers(void *args) {
    SeriesData *data = (SeriesData *)args;
    int count = 0;
    int i;
    for (i = 0; i < data->length; i++) {
        if (data->series[i] % 2 == 0)
            count++;
    }
    pthread_exit((void *)(intptr_t)count);
}

void *countOddNumbers(void *args) {
    SeriesData *data = (SeriesData *)args;
    int count = 0;
    int i;
    for (i = 0; i < data->length; i++) {
        if (data->series[i] % 2 != 0)
            count++;
    }
    pthread_exit((void *)(intptr_t)count);
}

void *calculateSum(void *args) {
    SeriesData *data = (SeriesData *)args;
    int sum = 0;
    int i;
    for (i = 0; i < data->length; i++) {
        sum += data->series[i];
    }

    FILE *fp = fopen("sum.txt", "w");
    if (fp == NULL) {
        perror("Error opening file.");
        pthread_exit(NULL);
    }

    fprintf(fp, "%d", sum);
    fclose(fp);

    pthread_exit((void *)(intptr_t)sum);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <N>\n", argv[0]);
        return 1;
    }

    int N = atoi(argv[1]);
    if (N <= 0) {
        printf("N should be a positive integer.\n");
        return 1;
    }
    printf("N=%d\n",N);

    int series[MAX_SERIES_LENGTH];
    SeriesData data = { series, 0 };
    series[0] = N;

    pthread_t thread_fib, thread_even, thread_odd, thread_sum;
    pthread_create(&thread_fib, NULL, fibonacciGenerator, (void *)&data);
    pthread_join(thread_fib, NULL);
    
    printf("ID = %lu, Series: ", thread_fib);
    for (int i = 0; i < data.length; i++) {
        printf("%d ", data.series[i]);
    }
    printf("\n");

    void *even_count;
    pthread_create(&thread_even, NULL, countEvenNumbers, (void *)&data);
    pthread_join(thread_even, &even_count);
    printf("ID = %lu, Even Numbers: %d\n", thread_even, (int)(intptr_t)even_count);
    
    void *odd_count;
    pthread_create(&thread_odd, NULL, countOddNumbers, (void *)&data);
    pthread_join(thread_odd, &odd_count);
    printf("ID = %lu, Odd Numbers: %d\n", thread_odd, (int)(intptr_t)odd_count);
    
    void *sum_value;
    pthread_create(&thread_sum, NULL, calculateSum, (void *)&data);
    pthread_join(thread_sum, &sum_value);
    printf("ID = %lu, Sum: %d\n", thread_sum, (int)(intptr_t)sum_value);

    return 0;
}
