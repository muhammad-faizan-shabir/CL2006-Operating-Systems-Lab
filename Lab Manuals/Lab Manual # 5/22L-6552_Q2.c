#include<unistd.h>
#include<fcntl.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<stdio.h>
#include<sys/wait.h>
#include<stdlib.h>
#include <ctype.h>

#include<string.h>
int main(int argc, char *argv[])
{
    int send_arr[]={1,5,7,2,15};
    int size= sizeof(send_arr);
    int recv_array[size];
    int fd1[2]; // read for child and write for parent
    int fd2[2]; // read for parent and write for child
    pipe(fd1);
    pipe(fd2);
    pid_t pid=fork();
    
 
    if(pid==0)
    {
        int sum=0;
        close(fd1[1]);
        close(fd2[0]);
        read(fd1[0],recv_array,size);
        for(int i=0;i<size;i++)
        {
            sum+=recv_array[i];

        }

        write(fd2[1],&sum,4);

    }
    else
    {
        printf("Array sent by Parent: %d, %d, %d, %d, %d\n",send_arr[0],send_arr[1],send_arr[2],send_arr[3],send_arr[4]);
        int result;
        close(fd1[0]);
        close(fd2[1]);
        write(fd1[1],send_arr,size);
        wait(NULL);
        read(fd2[0],&result,4);
        printf("Sum Received from child: %d\n",result);
    }
    return 0;
}
