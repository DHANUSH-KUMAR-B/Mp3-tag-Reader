#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "view.h"

int get_size(unsigned char *buffer)
{
    int size;

    size = ((buffer[0] << 24) |
            (buffer[1] << 16) |
            (buffer[2] << 8) |
            buffer[3]);

    return size;
}

void print_tag(char *name, char *data, int size)
{
    int i;

    printf("%s : ", name);

    for (i = 0; i < size; i++)
    {
        if (data[i] >= 32 && data[i] <= 126)
        {
            printf("%c", data[i]);
        }
    }

    printf("\n");
}

Status view_tags(MP3Info *mp3Info)
{
    unsigned char header[10];

    mp3Info->fptr_mp3 = fopen(mp3Info->filename, "rb");

    if (mp3Info->fptr_mp3 == NULL)
    {
        printf("Error: File cannot be opened\n");
        return e_failure;
    }

    /* Read ID3 header */

    if (fread(header, 1, 10, mp3Info->fptr_mp3) != 10)
    {
        printf("Error: Cannot read file\n");
        fclose(mp3Info->fptr_mp3);
        return e_failure;
    }

    /* Check ID3 */

    if (header[0] != 'I' ||
        header[1] != 'D' ||
        header[2] != '3')
    {
        printf("Error: ID3 tag not found\n");
        fclose(mp3Info->fptr_mp3);
        return e_failure;
    }

    printf("\n");
    printf("----------------------------------\n");
    printf("        MP3 TAG READER\n");
    printf("----------------------------------\n");

    while (1)
    {
        char frame[5];
        unsigned char size_buffer[4];
        unsigned char flags[2];
        int size;
        char *data;

        /* Read frame name */

        if (fread(frame, 1, 4, mp3Info->fptr_mp3) != 4)
        {
            break;
        }

        frame[4] = '\0';

        /* Read frame size */

        if (fread(size_buffer, 1, 4, mp3Info->fptr_mp3) != 4)
        {
            break;
        }

        size = get_size(size_buffer);

        /* Read flags */

        if (fread(flags, 1, 2, mp3Info->fptr_mp3) != 2)
        {
            break;
        }

        if (size <= 0 || size > 100000)
        {
            break;
        }

        data = malloc(size);

        if (data == NULL)
        {
            printf("Memory allocation failed\n");
            fclose(mp3Info->fptr_mp3);
            return e_failure;
        }

        if (fread(data, 1, size, mp3Info->fptr_mp3) != size)
        {
            free(data);
            break;
        }

        /*
         * First byte of text frame is encoding.
         * So actual text starts from data + 1.
         */

        if (strcmp(frame, "TIT2") == 0)
        {
            print_tag("Title", data + 1, size - 1);
        }
        else if (strcmp(frame, "TPE1") == 0)
        {
            print_tag("Artist", data + 1, size - 1);
        }
        else if (strcmp(frame, "TALB") == 0)
        {
            print_tag("Album", data + 1, size - 1);
        }
        else if (strcmp(frame, "TYER") == 0)
        {
            print_tag("Year", data + 1, size - 1);
        }
        else if (strcmp(frame, "TCON") == 0)
        {
            print_tag("Genre", data + 1, size - 1);
        }
        else if (strcmp(frame, "COMM") == 0)
        {
            print_tag("Comment", data + 1, size - 1);
        }

        free(data);
    }

    printf("----------------------------------\n");

    fclose(mp3Info->fptr_mp3);

    return e_success;
}