#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include "builtins.h"
#include "command.h"
#include "utils.h"

return_status redirect_output(const command *cmd, const int redirectFileType) {
    char *out_path = cmd->args[cmd->argc - 1];
    int fd = -1;
    if (cmd->redirect_append) {
        fd = open(out_path, O_WRONLY | O_CREAT | O_APPEND, 0644);
    } else {
        fd = open(out_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    }

    if (fd == -1) {
        perror("open");
        return STATUS_ERROR;
    }

    // redirect stdout to file
    if (dup2(fd , redirectFileType) == -1) {
        perror("dup2");
        close(fd);
        return STATUS_ERROR;
    }

    close(fd); // close the file, but stdout for child process still points to file

    const int last_pos = redirectFileType == STDOUT_FILENO ? cmd->redirect_stdout_pos : cmd->redirect_stderr_pos;
    cmd->args[last_pos] = NULL;

    return STATUS_SUCCESS;
}

return_status execute_shell_command(const command *cmd) {
    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return STATUS_ERROR;
    }

    // child process
    if (pid == 0) {
        if (cmd->redirect_stdout_pos > -1) {
            return_status status = redirect_output(cmd, STDOUT_FILENO);
            if (status == STATUS_ERROR) {
                return status;
            }
        } else if (cmd->redirect_stderr_pos > -1)  {
            return_status status = redirect_output(cmd, STDERR_FILENO);
            if (status == STATUS_ERROR) {
                return status;
            }
        }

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
