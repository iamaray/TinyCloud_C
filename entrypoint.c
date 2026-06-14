#include <stdio.h>
#include <string.h>
#include "models.h"
typedef enum
{
    CMD_CREATE,
    CMD_READ,
    CMD_UPDATE,
    CMD_DELETE,
    CMD_UNRECOGNIZED
} CrudCommand;

typedef enum
{
    TARGET_BUCKET,
    TARGET_OBJECT,
    TARGET_USER,
    TARGET_UNRECOGNIZED
} CrudTarget;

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

int main(int argc, char **argv)
{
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
            // create object object_key
            break;

        default:
            return 1;
        }

    case CMD_READ:
        /* code */
        break;

    case CMD_UPDATE:
        /* code */
        break;

    case CMD_DELETE:
        /* code */
        break;

    default:
        return 1;
    }

    return 0;
}
