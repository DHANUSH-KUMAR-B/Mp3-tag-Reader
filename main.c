#include <stdio.h>
#include <string.h>

#include "types.h"
#include "view.h"
#include "edit.h"

int main(int argc, char *argv[])
{
    MP3Info mp3Info;

    if (argc < 3)
    {
        printf("\n");
        printf("Usage:\n");
        printf("./a.out -v file.mp3\n");
        printf("./a.out -e -t value file.mp3\n");
        printf("./a.out -e -a value file.mp3\n");
        printf("./a.out -e -A value file.mp3\n");
        printf("./a.out -e -y value file.mp3\n");
        printf("./a.out -e -g value file.mp3\n");

        return e_failure;
    }

    /* View */

    if (strcmp(argv[1], "-v") == 0)
    {
        if (argc != 3)
        {
            printf("Invalid arguments\n");
            return e_failure;
        }

        mp3Info.filename = argv[2];

        if (view_tags(&mp3Info) == e_failure)
        {
            return e_failure;
        }
    }

    /* Edit */

    else if (strcmp(argv[1], "-e") == 0)
    {
        if (argc != 5)
        {
            printf("Invalid arguments\n");
            printf("./a.out -e -t value file.mp3\n");

            return e_failure;
        }

        mp3Info.filename = argv[4];

        if (edit_tag(&mp3Info, argv[2], argv[3]) == e_failure)
        {
            return e_failure;
        }
    }

    else
    {
        printf("Invalid option\n");
        printf("Use -v for view\n");
        printf("Use -e for edit\n");

        return e_failure;
    }

    return e_success;
}