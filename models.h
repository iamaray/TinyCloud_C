#include <sys/types.h>

#ifndef MODELS_H
#define MODELS_H

// create object args
typedef struct Object
{
    char *bucket_key;
    char *key;
    char *path;
} Object;

// create bucket args
typedef struct Bucket
{
    char *key;
} Bucket;

// typedef struct DataTable
// {
//     //
// } DataTable;

// typedef struct HashTable
// {
//     //
// } HashTable;

// typedef struct DB
// {
//     DataTable *data_table;
//     HashTable *hash_table;
//     int **new_items;
//     int **deleted_items;
// } DB;
// DB *create_db_from_csv(char *csv_path);
// int *teardown_db(DB *db);
// int insert(DB *db, void *item);
// int delete (DB *db, char *key);
// int get(DB *db, char *key);
// int replace(DB *db, char *key);

// typedef struct InstructionQueue
// {
//     // Storage instance instruction queue
// } InstructionQueue;
// typedef struct StorageInstance
// {
//     // persistant storage instance
// } StorageInstance;

// BUCKET CRUD
// int create_bucket(Bucket *bucket, HashTable *bckt_hash);
// char *list_buckets();
// char **list_bucket_objects(char *bucket_key, HashTable *bckt_hash);
// int resize_bucket(char *bucket_key, short *new_size, HashTable *bckt_hash);
// char **delete_bucket(char *bucket_key, HashTable *bckt_hash);
void big_endian_len_bytes(size_t key_len, unsigned char len_bytes[4]);
int put_bucket(char *key);
char *list_buckets();
char **list_bucket_objects(char *bucket_key);
int resize_bucket(char *bucket_key, short *new_size);
char **delete_bucket(char *bucket_key);

// OBJECT CRUD
// off_t get_file_size_helper(const char *path);
// char *transport_blob_helper(char *src_path, char *dst_path);
// int create_object(Object *object, HashTable *obj_hash);
// Object *read_object(char *object_key, HashTable *obj_hash);
// Object *update_object(char *object_key, Object *new_object, HashTable *obj_hash);
// Object *delete_object(char *object_key, HashTable *obj_hash);

int put_object(Object *object);
Object *read_object(char *object_key);
Object *update_object(char *object_key, Object *new_object);
Object *delete_object(char *object_key);

#endif