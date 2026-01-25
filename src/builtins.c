#include <stdbool.h>
#include <stdio.h>
#include "builtins.h"

void builtin_echo(const command *cmd) {
    if (cmd->args == NULL) {
        printf("\n");
    } else {
        printf("%s\n", cmd->args);
    }
}

void builtin_type(const command *cmd) {
    if (cmd->args == NULL) {
        printf(": not found\n");
    } else if (is_builtin(cmd->args)) {
        printf("%s is a shell builtin\n", cmd->args);
    } else if (cmd->type == EXEC) {
        printf("%s is %s\n", cmd->name, cmd->path);
    } else {
        command temp_cmd;
        temp_cmd.name = cmd->args;
        if (is_executable(&temp_cmd)) {
            printf("%s is %s\n", temp_cmd.name, temp_cmd.path);
        } else {
            printf("%s: not found\n", cmd->args);
        }
    }
}
