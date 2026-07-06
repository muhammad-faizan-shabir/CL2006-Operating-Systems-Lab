#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include<sys/wait.h>
#include<string.h>
#include<stdlib.h>
int main(int argc, char *argv[])
{
    printf("Updated array: ");

    int elements=0;
    char ch[2];
    ch[1]='\0';
    for(int i=0;argv[1][i]!='\0';i++)
    {
        if(argv[1][i]!=' ')
        {
            elements++;
            ch[0]=argv[1][i];
            printf("%s",ch);
        }   
    }

    printf("\n");

    printf("Elements in array: %d\n",elements);
    printf("Size f array: %d\n",elements);
    
    return 0;
}