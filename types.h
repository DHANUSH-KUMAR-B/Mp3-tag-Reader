#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>

typedef enum
{
    e_success,
    e_failure
} Status;

typedef struct
{
    char *filename;
    FILE *fptr_mp3;
} MP3Info;

#endif