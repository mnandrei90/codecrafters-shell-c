#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "builtins.h"

#ifdef _WIN32
    #include <windows.h>
    #include <direct.h>
    #ifndef PATH_MAX
        #define PATH_MAX MAX_PATH
    #endif
    #define getcwd _getcwd
#else
    #include <limits.h>
    #include <unistd.h>
    #ifndef PATH_MAX
        #define PATH_MAX 4096
    #endif
#endif

const builtint_entry BUILTIN_COMMANDS[] = {
    {"exit", builtin_exit},
    {"echo", builtin_echo},
    {"type", builtin_type},
    {"pwd", builtin_pwd}
};
const int BUILTIN_COMMANDS_COUNT = sizeof(BUILTIN_COMMANDS) / sizeof(BUILTIN_COMMANDS[0]);

void builtin_exit(const command *cmd) {
    exit(0);
}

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

void builtin_pwd(const command *cmd) {
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == NULL) {
        perror("getcwd");
    }

    printf("%s\n", cwd);
}

