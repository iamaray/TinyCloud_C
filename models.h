#include <sys/types.h>

#ifndef MODELS_H
#define MODELS_H

// create object args
typedef struct Object
{
    char *bucket_key;
    char *key;
    char *blob_path;
    off_t size;
} Object;

// create bucket args
typedef struct Bucket
{
    char *key;
} Bucket;

typedef struct HashTable
{
    // Hash table to act like a DB
} HashTable;
HashTable *create_hashtable(char *csv_path);

// BUCKET CRUD
int create_bucket(Bucket *bucket, HashTable *bckt_hash);
char **list_bucket_objects(char *bucket_key, HashTable *bckt_hash);
int resize_bucket(char *bucket_key, short *new_size, HashTable *bckt_hash);
char **delete_bucket(char *bucket_key, HashTable *bckt_hash);

// OBJECT CRUD
off_t get_file_size_helper(const char *path);
char *transport_blob_helper(char *src_path, char *dst_path);
int create_object(Object *object, HashTable *obj_hash);
Object *read_object(char *object_key, HashTable *obj_hash);
Object *update_object(char *object_key, Object *new_object, HashTable *obj_hash);
Object *delete_object(char *object_key, HashTable *obj_hash);

#endif