#include<unistd.h>
#include<fcntl.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
int main(int argc, char *argv[])
{
    int f;
    const char* file="Q2file";
    f=open(file,O_RDONLY);
    if(f==-1)
    {
        exit(0);
    }
   
    char ch[1];
    char*message1="The Original text: ";
    write(1,message1,strlen(message1));
    
     while(read(f,ch,1)>0)
    {
       
        write(1,ch,1);
     
    }
    ch[0]='\n';
    write(1,ch,1);
    
    close(f);

    f=open(file,O_RDONLY);
    lseek(f,1,SEEK_CUR);
    char*message2="Text After skipping alternate alphabets: ";
    write(1,message2,strlen(message2));
    while(read(f,ch,1)>0)
    {
        write(1,ch,1);
        lseek(f,1,SEEK_CUR);
    }
    ch[0]='\n';
    write(1,ch,1);
   
    return 0;
}
