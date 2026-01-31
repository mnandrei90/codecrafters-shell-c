#ifndef COMMAND_H
#define COMMAND_H

#include <stdbool.h>
#include <limits.h>
#include "utils.h"

typedef enum {
    UNKNOWN,
    BUILTIN,
    EXEC
} command_type;

typedef struct {
    char *name;
    char *args;
    char path[PATH_MAX];
    bool is_valid;
    command_type type;
} command;

return_status parse_command(char *input, command *cmd);

#endif
