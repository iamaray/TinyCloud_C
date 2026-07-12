#include <stdio.h>
#include <string.h>
#include "models.h"
#include "api.h"

static CrudCommand parse_crud_command(const char *s)
{
    if (strcmp(s, "create") == 0)
    {
        return CMD_CREATE;
    }
    if (strcmp(s, "read") == 0)
    {
        return CMD_READ;
    }
    if (strcmp(s, "update") == 0)
    {
        return CMD_UPDATE;
    }
    if (strcmp(s, "delete") == 0)
    {
        return CMD_DELETE;
    }
    return CMD_UNRECOGNIZED;
}

static CrudTarget parse_crud_target(const char *s)
{
    if (strcmp(s, "bucket") == 0)
    {
        return TARGET_BUCKET;
    }
    if (strcmp(s, "object") == 0)
    {
        return TARGET_OBJECT;
    }
    if (strcmp(s, "user") == 0)
    {
        return TARGET_USER;
    }
    return TARGET_UNRECOGNIZED;
}

static void print_usage(const char *program_name)
{
    fprintf(stderr, "Usage: %s <create|read|update|delete> <bucket|object>\n",
            program_name);
}

// static char *read_file_bytes(char *path)
// {
// }

int main(int argc, char **argv)
{

    // HashTable *bckt_hash = create_hashtable_from_csv("/db/bucket_store.csv");
    // HashTable *obj_hash = create_hashtable_from_csv("/db/object_store.csv");

    CrudCommand crud_command = parse_crud_command(argv[1]);
    CrudTarget crud_target = parse_crud_target(argv[2]);

    if (crud_command == CMD_UNRECOGNIZED)
    {
        fprintf(stderr, "Unknown command: %s\n", argv[1]);
        print_usage(argv[0]);
        return 1;
    }

    if (crud_target == TARGET_UNRECOGNIZED)
    {
        fprintf(stderr, "Unknown target: %s\n", argv[2]);
        print_usage(argv[0]);
        return 1;
    }

    // TODO: consider refactoring to route to CRUD under these arg count checks.

    if (crud_target == TARGET_BUCKET)
    {
        if (argc != 4)
        {
            print_usage(argv[0]);
            return 1;
        }
    }
    if (crud_target == TARGET_OBJECT)
    {
        if (argc != 6)
        {
            print_usage(argv[0]);
            return 1;
        }
    }

    switch (crud_command)
    {
    case CMD_CREATE:
        switch (crud_target)
        {
        case TARGET_BUCKET:
            char *bucket_name = argv[3];
            Bucket *bucket = malloc(sizeof(Bucket));
            if (bucket == NULL)
            {
                return 1;
            }
            bucket->key = bucket_name;

            return create_bucket(bucket);

        case TARGET_OBJECT:
            char *bucket_key = argv[3];
            char *obj_key = argv[4];
            char *file_path = argv[5];

            // char *blob_path = transport_blob_helper(file_path, "blobs");
            Object *obj = malloc(sizeof(Object));
            obj->key = obj_key;
            obj->bucket_key = bucket_key;

            // char *bytes = read_file_bytes(file_path);
            obj->path = file_path;

        default:
            return 1;
        }

    case CMD_READ:
        switch (crud_target)
        {
        case TARGET_BUCKET:
            break;

        case TARGET_OBJECT:
            break;

        default:
            return 1;
        }

    case CMD_UPDATE:
        switch (crud_target)
        {
        case TARGET_BUCKET:
            break;

        case TARGET_OBJECT:
            break;

        default:
            return 1;
        }

    case CMD_DELETE:
        switch (crud_target)
        {
        case TARGET_BUCKET:
            break;

        case TARGET_OBJECT:
            break;

        default:
            return 1;
        }

    default:
        return 1;
    }

    return 0;
}
