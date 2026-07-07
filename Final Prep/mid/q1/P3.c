#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

#define BUFFER_SIZE 20

void modifyString(char* str, int incrementer_value) {
    for(int i=0;i<BUFFER_SIZE;i++)
    {
        str[i]=str[i]+incrementer_value;
    }
}

int main() {

    pid_t pid;
    char buffer[BUFFER_SIZE];
    char data[] = "ihjfedcba.|987654321";
    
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

        printf("____P3 Parent Started____\n");

        sleep(4);
        int r2 =open("R2.txt",O_RDWR);

        read(r2,buffer,BUFFER_SIZE);

        write(fd2[1],buffer,BUFFER_SIZE);
        wait(NULL);
        read(fd1[0],buffer,BUFFER_SIZE);

        int r3=open("R3.txt",O_RDWR | O_CREAT,0666);
        write(r3,buffer,BUFFER_SIZE);



        printf("____P3 Parent Ended____\n");

        exit(EXIT_SUCCESS);

    } else { // Child process
        
        printf("____P3 Child Started____\n");

        read(fd2[0],buffer,BUFFER_SIZE);

        printf("Child received string from parent: %s\n", buffer);

        int flag=1;
        
        for(int i=0;i<BUFFER_SIZE;i++)
        {
            if(buffer[i]!=data[i])
            {
                flag=0;
                break;
            }
        }

        int incrementer;

        if(flag==1)
        {
            incrementer=3;

        }
        else
        {
            incrementer=2;

        }

        modifyString(buffer,incrementer);
        write(fd1[1],buffer,BUFFER_SIZE);

        printf("Child send string to parent: %s\n", buffer);
        
        printf("____P3 Child Ended____\n");

        exit(EXIT_SUCCESS);
    }
    
    return 0;
}
