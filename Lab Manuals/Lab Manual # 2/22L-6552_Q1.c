#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 1000
#define MAX_SUBSTRING_LENGTH 1000

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <file_name> <substring>\n", argv[0]);
        return 1;
    }

    char *file_name = argv[1];
    char *substring = argv[2];

    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", file_name);
        return 1;
    }

    char buffer[MAX_SUBSTRING_LENGTH];
    int occurrences = 0;

    while (fscanf(file, "%s", buffer) == 1) {
        if (strstr(buffer, substring) != NULL) {
            occurrences++;
        }
    }

    fclose(file);

    printf("Number of occurrences of '%s' in file '%s': %d\n", substring, file_name, occurrences);

    return 0;
}

