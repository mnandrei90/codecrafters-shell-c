#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "builtins.h"
#include "command.h"
#include "utils.h"

return_status execute_shell_command(const command *cmd) {
    // char *args[MAX_ARGS];
    // int argc = 0;
    // args[argc++] = cmd->name;
    //
    // if (cmd->args != NULL) {
    //     char *args_copy = cmd->args;
    //     char *token;
    //     while ((token = strsep(&args_copy, " ")) != NULL && argc < MAX_ARGS - 1) {
    //         if (*token != '\0') {
    //             args[argc++] = token;
    //         }
    //     }
    // }
    //
    // args[argc] = NULL;

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return STATUS_ERROR;
    }

    if (pid == 0) {
        // child process
        // execvp(args[0], args);
        execvp(cmd->args[0], cmd->args);

        perror("execvp");
        exit(1);
    }

    // parent process
    int status;
    waitpid(pid, &status, 0);

    return WIFEXITED(status) && WEXITSTATUS(status) == 0
        ? STATUS_SUCCESS : STATUS_ERROR;
}

return_status execute_command(const command *cmd) {
    if (!cmd->is_valid) {
        printf("%s: command not found\n", cmd->name);
        return STATUS_ERROR;
    }

    // execute builtin commands
    for (int i = 0; i < BUILTIN_COMMANDS_COUNT; i++) {
        if (strcmp(cmd->name, BUILTIN_COMMANDS[i].name) == 0) {
            BUILTIN_COMMANDS[i].exec(cmd);
            return STATUS_SUCCESS;
        }
    }

    // execute shell command
    if (cmd->type == EXEC) {
        execute_shell_command(cmd);
    }

    return STATUS_SUCCESS;
}
