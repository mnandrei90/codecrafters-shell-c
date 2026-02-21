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
    char **args;
    int argc;
    char path[PATH_MAX];
    bool is_valid;
    command_type type;
    int redirect_stdout_pos;
    int redirect_stderr_pos;
    bool redirect_append;
} command;

bool is_builtin(const char *command_name);
bool is_executable(command *input_command);
return_status parse_command(char *input, command *cmd);
void free_command(command *cmd);

#endif
