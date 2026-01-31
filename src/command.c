#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>
#include "command.h"
#include "utils.h"

const char* const BUILTIN_COMMANDS[] = {"exit", "echo", "type"};

return_status parse_command(char *input, command *input_command) {
    if (input == NULL || input_command == NULL) {
        return STATUS_ERROR;
    }

    char *space = strchr(input, ' ');
    if (space == NULL) {
        input_command->name = input;
        input_command->args = NULL;
    } else {
        *space = '\0';
        input_command->name = input;
        input_command->args = space + 1;
    }

    input_command->is_valid = false;
    input_command->type = UNKNOWN;

    if (is_builtin(input_command->name)) {
        input_command->is_valid = true;
        input_command->type = BUILTIN;
    } else if (is_executable(input_command)) {
        input_command->is_valid = true;
        input_command->type = EXEC;
    }

    return STATUS_SUCCESS;
}

bool is_builtin(const char *command_name) {
    if (command_name == NULL) {
        return false;
    }

    for (int i = 0; i < ARRAY_SIZE(BUILTIN_COMMANDS); i++) {
        if (strcmp(command_name, BUILTIN_COMMANDS[i]) == 0) {
            return true;
        }
    }

    return false;
}

bool is_executable(command *input_command) {
    char *path_env = getenv("PATH");
    if (path_env == NULL) {
        return false;
    }

    char path[PATH_MAX];
    strncpy(path, path_env, PATH_MAX - 1);
    path[PATH_MAX - 1] = '\0';

    char *path_ptr = (char *)&path;
    char *command_path = strsep(&path_ptr, PATH_LIST_SEP);
    while (command_path != NULL) {
        if (*command_path != '\0') {
            char full_path[PATH_MAX];
            snprintf(full_path, PATH_MAX, "%s%s%s", command_path, PATH_SEP, input_command->name);
            if (access(full_path, X_OK) == 0) {
                strncpy(input_command->path, full_path, PATH_MAX - 1);
                input_command->path[PATH_MAX - 1] = '\0';
                return true;
            }
        }
        command_path = strsep(&path_ptr, PATH_LIST_SEP);
    }

    return false;
}

