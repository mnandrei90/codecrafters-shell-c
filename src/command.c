#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdbool.h>
#include "command.h"
#include "builtins.h"
#include "utils.h"

bool is_builtin(const char *command_name) {
    if (command_name == NULL) {
        return false;
    }

    for (int i = 0; i < BUILTIN_COMMANDS_COUNT; i++) {
        if (strcmp(command_name, BUILTIN_COMMANDS[i].name) == 0) {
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

    char *path_ptr = path;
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

char **parse_args(char *input_args, int *argc) {
    if (input_args == NULL) {
        return NULL;
    }

    char **argsv = malloc(MAX_ARGS * sizeof(char*));
    if (argsv == NULL) {
        perror("malloc");
        *argc = 0;
        return NULL;
    }

    *argc = 0;
    bool in_quotes = false;
    char *token_start = NULL;


    char *token = (char*)malloc(1024 * sizeof(char));
    if (token == NULL) {
        perror("malloc");
        return NULL;
    }
    int token_pos = 0; // position in the token

    for (char *p = input_args; *p != '\0'; p++) {
        if (*p == '\'') {
            if (!in_quotes) {
                in_quotes = true;
            } else {
                in_quotes = false;
            }
        } else if (*p == ' ') {
            if (!in_quotes && token_pos > 0) {
                // if space and not in quotes save current token and start over
                // bash separates arguments by space
                token[token_pos++] = '\0';
                if (*argc < MAX_ARGS - 1) {
                    argsv[(*argc)++] = strdup(token);
                }
                token_pos = 0;
            } else if (in_quotes) {
                // if in quotes we save the space
                token[token_pos] = *p;
                token_pos++;
            }
        } else {
            token[token_pos] = *p;
            token_pos++;
        }
    }

    // handle last token
    if (token_pos > 0 && !in_quotes && *argc < MAX_ARGS - 1) {
        token[token_pos++] = '\0';
        argsv[(*argc)++] = strdup(token);
    }

    free(token);

    // for (char *p = input_args; *p != '\0'; p++) {
    //     if (*p == '\'') {
    //         if (!in_quotes) {
    //             in_quotes = true;
    //             token_start = p + 1; // start after quote
    //         } else {
    //             in_quotes = false;
    //             *p = '\0'; // terminate token
    //             if (*argc < MAX_ARGS - 1) {
    //                 argsv[(*argc)++] = token_start;
    //             }
    //             token_start = NULL;
    //         }
    //     } else if (*p == ' ' && !in_quotes){
    //         if (token_start != NULL) {
    //             *p = '\0';
    //             if (*argc < MAX_ARGS - 1) {
    //                 argsv[(*argc)++] = token_start;
    //             }
    //             token_start = NULL;
    //         }
    //     } else if (token_start == NULL && *p != ' ') {
    //         token_start = p;
    //     }
    // }

    // // handle last token
    // if (token_start != NULL && !in_quotes && *argc < MAX_ARGS - 1) {
    //     argsv[(*argc)++] = token_start;
    // }

    argsv[*argc] = NULL;
    return argsv;
}

return_status parse_command(char *input, command *input_command) {
    if (input == NULL || input_command == NULL) {
        return STATUS_ERROR;
    }

    int argc = 0;
    char **input_args = parse_args(input, &argc);
    if (input_args == NULL || argc == 0) {
        return STATUS_ERROR;
    }

    input_command->name = input_args[0];
    input_command->args = input_args;
    input_command->argc = argc;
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

void free_command(command *cmd) {
    if (cmd == NULL) {
        return;
    }

    if (cmd->args != NULL) {
        for (int i = 0; i < cmd->argc; i++) {
            if (cmd->args[i] != NULL) {
                free(cmd->args[i]);
            }
        }
        free(cmd->args);
    }
}
