#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

#define BUFFER_SIZE 20

void reverseString(char* str) {
    int s=0;
    int e=BUFFER_SIZE-1;
    char temp;
    while(s<e)
    {
        temp=str[s];
        str[s]=str[e];
        str[e]=temp;
        s++;
        e--;


    }
}

int main() {

    pid_t pid;
    char buffer[BUFFER_SIZE];
    
    // Create pipe
    int fd1[2];
    int fd2[2];

    pipe(fd1);
    pipe(fd2);

    // Fork a child process
    pid=fork();

    if (pid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    
    if (pid > 0) { // Parent process

        printf("____P2 Parent Started____\n");

        sleep(2);
        int r1=open("R1.txt",O_RDWR);
        read(r1,buffer,BUFFER_SIZE);

        write(fd2[1],buffer,BUFFER_SIZE);

        wait(NULL);
        read(fd1[0],buffer,BUFFER_SIZE);
        int r2=open("R2.txt",O_RDWR | O_CREAT,0666);

        write(r2,buffer,BUFFER_SIZE);

        printf("____P2 Parent Ended____\n");

        exit(EXIT_SUCCESS);

    } else { // Child process
        
        printf("____P2 Child Started____\n");

        read(fd2[0],buffer,BUFFER_SIZE);

        printf("Child received string from parent: %s\n", buffer);
        
        reverseString(buffer);
        write(fd1[1],buffer,BUFFER_SIZE);

        printf("Child send string to parent: %s\n", buffer);
        
        printf("____P2 Child Ended____\n");

        exit(EXIT_SUCCESS);
    }
    
    return 0;
}
