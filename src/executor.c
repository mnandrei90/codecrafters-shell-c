#include "builtins.h"
#include "command.h"
#include "utils.h"
#include <stdio.h>
#include <string.h>

return_status execute_command(const command *cmd) {
    if (!cmd->is_valid) {
        printf("%s: command not found\n", cmd->name);
        return STATUS_ERROR;
    }

    if (strcmp(cmd->name, "echo") == 0) {
        builtin_echo(cmd);
    } else if (strcmp(cmd->name, "type") == 0) {
        builtin_type(cmd);
    }

    return STATUS_SUCCESS;
}
