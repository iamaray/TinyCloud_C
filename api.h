// CRUD command types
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