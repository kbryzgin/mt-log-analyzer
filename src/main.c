#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <errno.h>
#include <stdbool.h>
#include <sys/types.h>

static int process_file(const char* file_path)
{
    FILE* file = fopen(file_path, "r");
    if (file == NULL)
    {
        perror(file_path);
        return -1;
    }

    char* line = NULL;
    size_t capacity = 0;
    ssize_t chars_read;
    size_t line_num = 1;

    int result = 0;

    while ((chars_read = getline(&line, &capacity, file)) != -1)
    {
        printf(
            "Line %zu, chars read %zd: %s",
            line_num++, chars_read, line
        );
    }
        
    if (ferror(file) || !feof(file))
    {
        perror("File reading error.");
        result = -1;
    }
        
    free(line);

    if (fclose(file) == EOF)
    {
        perror("File closing error");
        result = -1;
    }
   
    return result;
}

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
    
    while (true)
    {
        errno = 0;
        entry = readdir(logs_dir);

        if (entry == NULL)
        {
            if (errno != 0)
            {
                perror("Error reading directory");
                closedir(logs_dir);
                return EXIT_FAILURE;
            }

            break;
        }


        char file_path[4096];
        int written = snprintf(
            file_path,
            sizeof(file_path),
            "%s/%s",
            logs_path,
            entry->d_name
        );
        
        if (written < 0 || (size_t)written >= sizeof(file_path))
        {
            fprintf(stderr, "Cannot build path for: %s\n", entry->d_name);
            continue;
        }

        struct stat st;
        
        if (stat(file_path, &st) == -1)
        {
            perror(file_path);
            continue;
        }

        if (S_ISREG(st.st_mode))
        {
            printf("%s\n", file_path);
        }
    }
    
    
    if (closedir(logs_dir) == -1)
    {
        perror("Error closing directory");
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}
