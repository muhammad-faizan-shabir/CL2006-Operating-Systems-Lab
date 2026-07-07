#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

off_t getFileSize(int fd) // function to get size of file in bytes 
{
    struct stat fileStat;
    fstat(fd, &fileStat);
    return fileStat.st_size;
}

int replaceWordInFile(const char *fileName, const char *wordToReplace, const char *replacementWord) // function for word replacement
{
    int fd = open(fileName, O_RDWR); // open the file
    if (fd < 0) 
    {
        printf("Error! file not opened\n");
        return 0;
    }

    off_t fileSize = getFileSize(fd); // get size of file in bytes
    if (fileSize < 0) 
    {
        printf("Error getting file size\n");
        close(fd);
        return 0;
    }

    char *map = mmap(NULL, fileSize, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0); // mapping the file to process's address space
    if (map == MAP_FAILED) 
    {
        perror("mmap");
        close(fd);
        return 0;
    }

    printf("Original file contents:\n%s",map);  // print original file contents
    printf("-------------------------------\n");

    char *ptr = map;
    while ((ptr = strstr(ptr, wordToReplace)) != NULL)  // loop over the contents of the file for word replacement
    {
        memmove(ptr + strlen(replacementWord), ptr + strlen(wordToReplace), strlen(ptr + strlen(wordToReplace)) + 1);
        memcpy(ptr, replacementWord, strlen(replacementWord));
        ptr += strlen(replacementWord);
    }

    printf("Modified file contents:\n%s\n",map); // print modified file contents
 
    if (munmap(map, fileSize) == -1) 
    {
        perror("munmap");
        close(fd);
        return 0;
    }

    close(fd); // close the file

    return 1; // return success status 1
}

int main(int argc, char *argv[]) 
{
    if (argc != 4)  // check for the required parameters
    {
        printf("Error! exactly 3 parameters needed: fileName,wordToReplace and replacementWord\n");
        return 0;
    }

    int success =replaceWordInFile(argv[1], argv[2], argv[3]); // cal the word replacement function
    
    if(success==1) // print success message if word replacement is successful
    {
        printf("Word replaced successfully!\n");
    }
    else
    {
        printf("Word replacement failed!\n");
    }
    
    return 0;
}
