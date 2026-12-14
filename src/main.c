#include <stdio.h>
#include <stdlib.h>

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

    return EXIT_SUCCESS;
}
