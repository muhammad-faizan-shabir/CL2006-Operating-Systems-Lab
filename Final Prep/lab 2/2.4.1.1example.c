#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
int main(int argc, char *argv[])
{
printf("PID of example.c = %d\n", getpid());
char *args[] = {"OS/hello", "C", "Programming", NULL};
execv(args[0], args);
printf("Back to example.c");
return 0;
}
