#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include<sys/wait.h>
#include <ctype.h>

#include<string.h>
int main(int argc, char *argv[])
{
    
    for(int i=0;argv[1][i]!='\0';i++)
    {
        if(!isalpha(argv[1][i]))
        {
            argv[1][i]=' ';
        }
    }

    printf("Special Characters removed!\n");
    printf("Calling exec\n");


    char*binaryPath ="CountElementsAndSize";
    char*args[]={binaryPath,argv[1],NULL};
    execv (binaryPath,args);



    return 0;
}
