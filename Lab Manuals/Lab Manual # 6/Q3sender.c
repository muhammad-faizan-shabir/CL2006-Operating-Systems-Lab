#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<sys/wait.h>
#include<string.h>
int main(int argc,char*argv[])
{
    char*pipe_name=argv[1];
    int fd=open(pipe_name,O_RDWR);
    char operator= argv[2][0];
    write(fd,&operator,sizeof(char));
    printf("Data sent to worker process: %s ",&operator);


    int operand1=0;
    for(int i=0;argv[3][i]!='\0';i++)
    {
        operand1 = (operand1*10)+ argv[3][i] -48 ;
    }
    write(fd,&operand1,sizeof(int));
    printf("%d ",operand1);
    int operand2=0;

    for(int i=0;argv[4][i]!='\0';i++)
    {
        operand2=(operand2*10)+ argv[4][i]-48;

    }
    write(fd,&operand2,sizeof(int));
    printf("%d \n",operand2);
    sleep(2);

    int result=0;

    read(fd,&result,sizeof(int));
    printf("The result received from worker process: %d\n",result);


    close(fd);
    return 0;
}