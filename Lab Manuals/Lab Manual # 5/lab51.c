#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include<sys/wait.h>
#include<string.h>
#include<stdlib.h>
int main(int argc, char *argv[])
{
    char buf[2];
    int fd[2];
    pipe(fd);
    pid_t cpid;
    cpid=fork();
    
    if(cpid==0)
    {
        close(fd[1]);
        
        while(1)
        {
        
            int i=(read(fd[0],buf,1));
            if(1)
            {
               break;
            }
            printf("%s\n",buf);
        }
        
        //close(fd[0]);
        
        _exit(0);
        
    }
    else
    {
        close(fd[0]);
        write(fd[1],argv[1],strlen(argv[1]));
        wait(NULL);
        close(fd[1]);
        _exit(0);
    }
    
}
