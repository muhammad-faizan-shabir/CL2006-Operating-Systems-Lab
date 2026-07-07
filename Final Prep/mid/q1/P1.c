#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string.h>

#include <ctype.h>


#define BUFFER_SIZE 20

void modifyString(char* str) {
    for(int i=0;i<BUFFER_SIZE;i++)
    {
        if (!(isalnum(str[i])))
        {
            if(i%2==0)
            {
                str[i]='-';

            }
            else
            {
                str[i]='.';

            }

        }
    }
}

int main (){
    
    pid_t pid;
    char buffer[BUFFER_SIZE];
    char data[] = "123456789|.abcdefjhi";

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

    if (pid == 0) { // Child process

        printf("____P1 Child Started____\n");

        int signal;
        read(fd2[0],&signal,sizeof(int));
        int r3= open("R3.txt",O_RDONLY);

        if(r3==-1)
        {
            printf("R3 did not open\n");
            return 0;
        }

        read(r3,buffer,BUFFER_SIZE);
        modifyString(buffer);
        write(fd1[1],buffer,BUFFER_SIZE);



        printf("____P1 Child Ended____\n");

        exit(EXIT_SUCCESS);
        
    } else { // Parent process

        printf("____P1 Parent Started____\n");
        

        int r1=open("R1.txt",O_RDWR | O_CREAT,0666);
        if(r1==-1)
        {
            printf("File R1 did not open\n");
            return 0;
        }
        write(r1,data,BUFFER_SIZE);
        sleep(8);

        int r3=open("R3.txt",O_RDONLY);
        read(r3,buffer,BUFFER_SIZE);
        
        

        printf("Child received string from parent: %s\n", buffer);

        int signal=1;
        write(fd2[1],&signal,sizeof(int));

        wait(NULL);
        
        read(fd1[0],buffer,BUFFER_SIZE);

        printf("Child send string to parent: %s\n", buffer);

        int res=open("Results.txt",O_RDWR | O_CREAT,0666);
        if(res==-1)
        {
            printf("Results did not open \n");
            return 0;
        }

        write(res,buffer,BUFFER_SIZE);
        
        printf("____P1 Parent Ended____\n");

        exit(EXIT_SUCCESS);
    }

    return 0;
}

