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
    char*file_name=argv[2];
    int pipe=open(pipe_name,O_RDWR);
    int fd= open(file_name,O_RDWR);

    pid_t pid=fork();
    if(pid==-1)
    {
        printf("Fork failed\n");
    }
    else if(pid>0)
    {
        char ch;
        while(read(fd,&ch,1)>0)
        {
            write(pipe,&ch,1);
        }
        printf("Data sent to child\n");
        wait(NULL);
        printf("Data received from child: ");
        while(read(pipe,&ch,1)>0)
        {
            write(1,&ch,1);
        }
        ch='\n';

        write(1,&ch,1);

        close(fd);
        close(pipe);
    }
    else
    {
        char ch;
        char str[100];
        int i=0;
        while(read(pipe,&ch,1)>0)
        {
            str[i]=ch;
            i++;
        }
        str[i]='\0';

        for(int j=0;str[j]!='\0';j++)
        {
            if(str[j]=='.'||str[j]==',')
            {
                str[j]=' ';
            }

        }

        int size=strlen(str);

        write(pipe,str,size);
        printf("For Parent %d request, all parts removed\n",getpid());





    }




    close(pipe);
    return 0;
}