#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "models.h"

// big-endian length bytes
void big_endian_len_bytes(size_t key_len, unsigned char len_bytes[4])
{
    uint32_t num_key_bytes = (uint32_t)key_len;

    len_bytes[0] = (unsigned char)(num_key_bytes >> 24);
    len_bytes[1] = (unsigned char)(num_key_bytes >> 16);
    len_bytes[2] = (unsigned char)(num_key_bytes >> 8);
    len_bytes[3] = (unsigned char)num_key_bytes;
}

// appends [num bytes bucket key][bucket key bytes] to db/bucket_store.bin
int put_bucket(char *key)
{
    const char *store_name = "db/bucket_store.bin";
    FILE *store = fopen(store_name, "ab");

    if (store == NULL)
    {
        perror("fopen");
        return -1;
    }
    // char *key = bucket->key;
    size_t key_len = strlen(key);

    if (key_len > UINT32_MAX)
    {
        fprintf(stderr, "key too long\n");
        return -1;
    }

    unsigned char len_bytes[4];
    big_endian_len_bytes(key_len, len_bytes);

    if (fwrite(len_bytes, 1, sizeof(len_bytes), store) != sizeof(len_bytes))
    {
        perror("fwrite length");
        fclose(store);
        return -1;
    }

    if (fwrite(key, 1, key_len, store) != key_len)
    {
        perror("fwrite data");
        fclose(store);
        return -1;
    }

    fclose(store);

    return 0;
}

// char **list_bucket_objects(char *bucket_key)
// {
// }

// char **delete_bucket(char *bucket_key)
// {
// }
