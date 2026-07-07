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
    char data[1000];
    int file=open(argv[1],O_RDWR);
    dup2(file,0);
    int i=0;
    for(i=0;read(0,&data[i],1)>0;i++)
    {

    }
    data[i]='\0';

    int out=open("output.txt",O_RDWR|O_CREAT,0644);

    dup2(out,1);

    printf("%s",data);
    //close(0);
    //close(1);
    return 0;
}
