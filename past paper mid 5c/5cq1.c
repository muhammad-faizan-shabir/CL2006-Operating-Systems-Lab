#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdbool.h>
#include <sys/types.h>
#include<sys/stat.h>
#include <ctype.h>
#include <pthread.h>

int main(int argc,char*argv[])
{
    int pipe1[2];
    int pipe_1[2];
    int pipe2[2];
    pipe(pipe1);
    pipe(pipe_1);
    pipe(pipe2);
    int signal=1;
    //write(pipe_1[1],&signal,sizeof(int));
    pid_t pid1= fork();

    if(pid1<0)
    {
        printf("Fork failed\n");
        return 0;
    }
    else if(pid1==0)
    {
        close(pipe_1[1]);
        close(pipe1[0]);
        
        while(signal==1)
        {
            int x=(rand(time(0))%100)+1;
            printf("%d\n",x);
            write(pipe1[1],&x,sizeof(int));
            //sleep(1);
            read(pipe_1[0],&signal,sizeof(int));

        }


    }
    else
    {
        pid_t pid2=fork();
        if(pid2<0)
        {
            printf("Fork failed\n");
            return 0;
        }
        else if(pid2==0)
        {
            int arr[1000];
            int i=0;
            while(1)
            {
                read(pipe1[0],&(arr[i++]),sizeof(int));
                printf(" %d\n",arr[i-1]);
                if(arr[i-1]==50)
                {
                    signal=0;
                    write(pipe_1[1],&signal,sizeof(int));
                    break;
                }
                signal=1;
                write(pipe_1[1],&signal,sizeof(int));
                //sleep(1);
                
            }
            printf("i=%d\n",i);
            int size=i;
            int bytes= sizeof(int)*size;
            write(pipe2[1],&bytes,sizeof(int));
            
            write(pipe2[1],arr,bytes);

        }
        else
        {
            wait(NULL);
            wait(NULL);
            int arr[1000];
            int size;
            read(pipe2[0],&size,sizeof(int));
            printf("  %d\n",size);
            read(pipe2[0],arr,size);


            for(int i=0;i<size/sizeof(int);i++)
            {
                printf("%d ",arr[i]);
            }
            printf("\n");

        }


    }
    return 0;
}