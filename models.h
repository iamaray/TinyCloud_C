#include <stdio.h>
#include <stdlib.h>

typedef struct Object
{
    char *bucket_key;
    char *key;
    char *blob_id;
    short size;
} Object;

typedef struct Bucket
{
    char *key;
    char *allowed_size;
} Bucket;
