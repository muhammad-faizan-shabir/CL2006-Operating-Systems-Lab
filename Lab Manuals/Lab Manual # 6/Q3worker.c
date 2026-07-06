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
    char operator;
    int operand1=0;
    int operand2=0;
    int result=-1;
    read(fd,&operator,sizeof(char));
    read(fd,&operand1,sizeof(int));
    read(fd,&operand2,sizeof(int));
    printf("Data received from sender process: %s %d %d \n",&operator,operand1,operand2);

    if(operator=='+')
    {
        result=operand1+operand2;
    }
    else if(operator=='-')
    {
        result=operand1-operand2;
    }
    else if(operator=='*')
    {
        result=operand1*operand2;
    }
    else if(operator=='/')
    {
        if(operand2==0)
        {
            printf("Division by zero not possible\n");
        }
        else
        {
            result= operand1/operand2;
        }

    }
    else
    {
        printf("Invalid operator\n");
    }
    

    printf("Data sent to process sender: %d\n",result);
    write(fd,&result,sizeof(int));


    close(fd);
    return 0;
}