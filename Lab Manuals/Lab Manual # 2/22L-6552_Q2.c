#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

void childProcess(const char *file_name) {
    FILE *file = fopen(file_name, "r");
    
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    int specialSymbolCount = 0;
    int ch;

    while ((ch = fgetc(file)) != EOF) {
        if (ch == '(' || ch == '.' || ch == ';' || ch == ':') {
            specialSymbolCount++;
        }
    }

    fclose(file);

    printf("Child process: Special symbols count in file '%s': %d\n", file_name, specialSymbolCount);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    const char *file_name = argv[1];

    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (child_pid == 0) {
        // Child process
        childProcess(file_name);
        exit(EXIT_SUCCESS);
    } else {
        // Parent process
        int status;
        waitpid(child_pid, &status, 0);

        if (WIFEXITED(status)) {
            printf("Parent process: Program completed\n");
        } else {
            printf("Parent process: Child process did not exit normally\n");
        }
    }

    return 0;
}

