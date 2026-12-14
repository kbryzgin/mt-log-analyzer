#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>

int main (int argc, char* argv[])
{
    if (argc != 2)
    {
        fprintf(
            stderr,
            "Incorrect number of arguments. Usage: %s <logs path>\n", argv[0]
        );
        return EXIT_FAILURE;
    }

    const char* logs_path = argv[1];
    printf("Logs path: %s\n", logs_path);

    DIR* logs_dir = opendir(logs_path);
    if (logs_dir == NULL)
    {
        perror("Error opening directory");
        return EXIT_FAILURE;
    }

    struct dirent* entry;
    
    while ((entry = readdir(logs_dir)) != NULL)
    {
        printf("%s\n", entry->d_name);
    }

    closedir(logs_dir);

    return EXIT_SUCCESS;
}
