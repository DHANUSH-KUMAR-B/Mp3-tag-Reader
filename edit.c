#include <stdio.h>
#include <string.h>
#include "edit.h"

int get_frame_size(unsigned char *buffer)
{
    int size;

    size = ((buffer[0] << 24) |
            (buffer[1] << 16) |
            (buffer[2] << 8) |
            buffer[3]);

    return size;
}

void put_size(unsigned char *buffer, int size)
{
    buffer[0] = (size >> 24) & 0xFF;
    buffer[1] = (size >> 16) & 0xFF;
    buffer[2] = (size >> 8) & 0xFF;
    buffer[3] = size & 0xFF;
}

char *get_frame_name(char *option)
{
    if (strcmp(option, "-t") == 0)
        return "TIT2";

    if (strcmp(option, "-a") == 0)
        return "TPE1";

    if (strcmp(option, "-A") == 0)
        return "TALB";

    if (strcmp(option, "-y") == 0)
        return "TYER";

    if (strcmp(option, "-g") == 0)
        return "TCON";

    return NULL;
}

Status edit_tag(MP3Info *mp3Info, char *option, char *new_value)
{
    FILE *fp;
    unsigned char header[10];

    char *required_frame;

    required_frame = get_frame_name(option);

    if (required_frame == NULL)
    {
        printf("Invalid edit option\n");
        return e_failure;
    }

    fp = fopen(mp3Info->filename, "r+b");

    if (fp == NULL)
    {
        printf("Error: Cannot open file\n");
        return e_failure;
    }

    /* Read ID3 header */

    if (fread(header, 1, 10, fp) != 10)
    {
        fclose(fp);
        return e_failure;
    }

    if (header[0] != 'I' ||
        header[1] != 'D' ||
        header[2] != '3')
    {
        printf("ID3 tag not found\n");
        fclose(fp);
        return e_failure;
    }

    while (1)
    {
        char frame[5];
        unsigned char size_buffer[4];
        unsigned char flags[2];

        int size;
        long position;

        position = ftell(fp);

        if (fread(frame, 1, 4, fp) != 4)
        {
            break;
        }

        frame[4] = '\0';

        if (fread(size_buffer, 1, 4, fp) != 4)
        {
            break;
        }

        size = get_frame_size(size_buffer);

        if (fread(flags, 1, 2, fp) != 2)
        {
            break;
        }

        if (size <= 0 || size > 100000)
        {
            break;
        }

        if (strcmp(frame, required_frame) == 0)
        {
            int new_size;
            unsigned char new_size_buffer[4];
            int i;

            /*
             * One extra byte is required for encoding.
             */

            new_size = strlen(new_value) + 1;

            if (new_size > size)
            {
                printf("New value is too long\n");
                printf("Existing size : %d\n", size);
                fclose(fp);
                return e_failure;
            }

            put_size(new_size_buffer, new_size);

            /* Move to frame size */

            fseek(fp, position + 4, SEEK_SET);

            fwrite(new_size_buffer, 1, 4, fp);

            /* Move to frame data */

            fseek(fp, position + 10, SEEK_SET);

            /* Encoding */

            fputc(0, fp);

            /* New value */

            fwrite(new_value, 1, strlen(new_value), fp);

            /* Clear remaining old data */

            for (i = new_size; i < size; i++)
            {
                fputc(0, fp);
            }

            printf("Tag updated successfully\n");

            fclose(fp);

            return e_success;
        }

        fseek(fp, size, SEEK_CUR);
    }

    printf("Tag not found\n");

    fclose(fp);

    return e_failure;
}