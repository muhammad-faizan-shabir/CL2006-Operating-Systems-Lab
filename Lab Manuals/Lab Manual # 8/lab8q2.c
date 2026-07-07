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
    int input=open(argv[2],O_RDONLY);
    int output=open(argv[4],O_WRONLY);

    dup2(input,0);
    dup2(output,1);
    char ch;

    while(read(0,&ch,1)>0)
    {
        write(1,&ch,1);
    }

    close(0);
    close(1);
    return 0;

}