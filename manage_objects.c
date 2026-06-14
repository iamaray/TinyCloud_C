#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "models.h"

char *transport_blob_helper(char *src_path, char *dst_path)
{
}

off_t get_file_size_helper(const char *path)
{
    
}

int create_object(Object *object, HashTable *obj_hash)
{
}

Object *read_object(char *object_key, HashTable *obj_hash)
{
}

Object *update_object(char *object_key, Object *new_object, HashTable *obj_hash)
{
}

Object *delete_object(char *object_key, HashTable *obj_hash)
{
}