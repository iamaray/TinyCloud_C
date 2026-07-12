#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include <sys/stat.h>

#include "models.h"

// TODO
int check_bucket_key_valid(char *key)
{
    return 0;
}

typedef struct FileInfo
{
    unsigned char *buff;
    size_t n;
} FileInfo;

int check_file_size(char *path, FileInfo *finfo)
{
    struct stat st;
    if (stat(path, &st) != 0)
    {
        return -1;
    }

    if ((uint64_t)st.st_size > UINT32_MAX)
    {
        return -1;
    }

    finfo->n = (size_t)(uint64_t)st.st_size;
    return 0;
}

int read_file_bytes(FILE *file, FileInfo *finfo)
{
    if (finfo->n == NULL)
    {
        return -1;
    }
    unsigned char *buff[finfo->n];
    size_t n = fread(buff, 1, sizeof(buff), file);
    if (finfo->n != n)
    {
        return -1;
    }

    return 0;
}

// appends [len_key][len_bucket_key][len_bytes][key][bucket_key][bytes] to
// db/object_store.bin.
int put_object(Object *object)
{
    const char *store_name = "db/object_store.bin";
    FILE *store = NULL;
    FileInfo *finfo = NULL;
    int result = -1;

    if (object == NULL ||
        object->key == NULL ||
        object->bucket_key == NULL ||
        object->path == NULL)
    {
        fprintf(stderr, "invalid object\n");
        return -1;
    }

    if (store == NULL)
    {
        perror("fopen");
        fclose(store);
        return -1;
    }

    // check key for violations
    char *key = object->key;
    size_t key_len = strlen(key);

    if (key_len > UINT32_MAX)
    {
        fprintf(stderr, "key too long\n");
        fclose(store);
        return -1;
    }

    // check bucket key for violations
    char *bucket_key = object->bucket_key;
    // TODO: check bucket_key valid
    if (check_bucket_key_valid(bucket_key) != 0)
    {
        fprintf(stderr, "bucket key not found\n");
        fclose(store);
        return -1;
    }
    size_t bucket_key_len = strlen(bucket_key);
    if (bucket_key_len > UINT32_MAX)
    {
        fprintf(stderr, "bucket key too long\n");
        return -1;
    }

    // get file info
    char *path = object->path;
    if (check_file_size(path) != 0)
    {
        fprintf(stderr, "file size too large\n");
        return -1;
    }
    FileInfo *finfo = read_file_bytes(path);
    if (finfo == NULL)
    {
        fprintf(stderr, "failed to read file\n");
        fclose(store);
        return -1;
    }
    const unsigned char *bytes =
        (const unsigned char *)finfo->buff;
    size_t bytes_len = finfo->n;

    if (bytes_len > UINT32_MAX)
    {
        fprintf(stderr, "file too large\n");
        goto cleanup;
    }

    if (bytes == NULL && bytes_len != 0)
    {
        fprintf(stderr, "invalid file buffer\n");
        goto cleanup;
    }

    store = fopen(store_name, "ab");
    if (store == NULL)
    {
        perror("fopen");
        goto cleanup;
    }

    unsigned char key_len_bytes[4];
    unsigned char bucket_key_len_bytes[4];
    unsigned char bytes_len_bytes[4];

    big_endian_len_bytes(key_len, key_len_bytes);
    big_endian_len_bytes(bucket_key_len, bucket_key_len_bytes);
    big_endian_len_bytes(bytes_len, bytes_len_bytes);

    // [len_key] (4 bytes)
    if (fwrite(key_len_bytes, 1, sizeof(key_len_bytes), store) != sizeof(key_len_bytes))
    {
        perror("key fwrite length");
        fclose(store);
        return -1;
    }

    // [len_key][len_bucket_key] (8 bytes)
    if (fwrite(bucket_key_len_bytes, 1, sizeof(bucket_key_len_bytes), store) != sizeof(bucket_key_len_bytes))
    {
        perror("bucket key fwrite length");
        fclose(store);
        return -1;
    }

    // [len_key][len_bucket_key][len_bytes]
    // (12 bytes)
    if (fwrite(bytes_len_bytes, 1, sizeof(bytes_len_bytes), store) != sizeof(bytes_len_bytes))
    {
        perror("bytes len fwrite length");
        fclose(store);
        return -1;
    }

    // [len_key][len_bucket_key][len_bytes][key]
    // (12 + len_key bytes)
    if (fwrite(key, 1, key_len, store) != key_len)
    {
        perror("key fwrite length");
        fclose(store);
        return -1;
    }

    // [len_key][len_bucket_key][len_bytes][key][bucket_key]
    // (12 + len_key + len_bucket_key bytes)
    if (fwrite(bucket_key, 1, bucket_key_len, store) != bucket_key_len)
    {
        perror("bucket_key fwrite length");
        fclose(store);
        return -1;
    }

    // [len_key][len_bucket_key][len_bytes][key][bucket_key][bytes]
    // (12 + len_key + len_bucket_key + len_bytes bytes)
    if (fwrite(bytes, 1, bytes_len, store) != bytes_len)
    {
        perror("bytes fwrite length");
        fclose(store);
        return -1;
    }
    if (fclose(store) != 0)
    {
        store = NULL;
        perror("fclose");
        goto cleanup;
    }
    store = NULL;

    result = 0;

cleanup:
    if (store != NULL)
    {
        fclose(store);
    }

    if (finfo != NULL)
    {
        free(finfo->buff);
        free(finfo->n);
    }
    return result;
}

Object *read_object(char *object_key)
{
}

Object *update_object(char *object_key, Object *new_object)
{
}

Object *delete_object(char *object_key)
{
}