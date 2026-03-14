#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include "builtins.h"
#include "command.h"
#include "command_pipeline.h"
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

void execute_builtin_forked(const command *cmd) {
    for (int i = 0; i < BUILTIN_COMMANDS_COUNT; i++) {
        if (strcmp(cmd->name, BUILTIN_COMMANDS[i].name) == 0) {
            if (BUILTIN_COMMANDS[i].executableInPipe) {
                BUILTIN_COMMANDS[i].exec(cmd);
            }
            exit(0);
        }
    }

    // normally, this line shouldn't be reached
    exit(1);
}

void close_pipes(int pipes[][2], int pipes_count) {
    if (pipes == NULL || pipes_count == 0) {
        return;
    }

    for (int i = 0; i < pipes_count; i++) {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }
}

return_status execute_pipeline(command_pipeline *pipeline) {
    if (pipeline == NULL || pipeline->commands_count == 0) {
        return STATUS_ERROR;
    }

    if (pipeline->commands_count == 1) {
        return execute_command(&pipeline->commands[0]);
    }

    // create pipes
    int num_pipes = pipeline->commands_count - 1;
    int pipes[num_pipes][2];
    pid_t pids[pipeline->commands_count];

    for (int i = 0; i < num_pipes; i++) {
        if (pipe(pipes[i]) == -1) {
            perror("pipe");
            return STATUS_ERROR;
        }
    }

    for (int i = 0; i < pipeline->commands_count; i++) {
        command *cmd = &pipeline->commands[i];
        if (!cmd->is_valid) {
            printf("%s: command is not valid\n", cmd->name);
            close_pipes(pipes, num_pipes);
            return STATUS_ERROR;
        }

        pids[i] = fork();
        if (pids[i] == -1) {
            perror("fork");
            return STATUS_ERROR;
        }

        if (pids[i] == 0) { // child process
            // redirect stdin from previous pipe
            if (i > 0) {
                if (dup2(pipes[i-1][0], STDIN_FILENO) == -1) {
                    perror("dup2");
                    exit(1);
                }
            }
            
            // redirect stdout to next pipe
            if (i < pipeline->commands_count - 1) {
                if (dup2(pipes[i][1], STDOUT_FILENO) == -1) {
                    perror("dup2");
                    exit(1);
                }
            }

            close_pipes(pipes, num_pipes);

            // handle file redirects for last command
            if (i == pipeline->commands_count - 1) {
                if (cmd->redirect_stdout_pos > -1) {
                    redirect_output(cmd, STDOUT_FILENO);
                } else if (cmd->redirect_stderr_pos > -1) {
                    redirect_output(cmd, STDERR_FILENO);
                }
            }

            // execute the command
            if (cmd->type == BUILTIN) {
                execute_builtin_forked(cmd);
            } else {
                execvp(cmd->args[0], cmd->args);
                perror("execvp");
                exit(1);
            }
        }
    }

    // parent process
    close_pipes(pipes, num_pipes);

    // wait for children
    int status;
    return_status result = STATUS_SUCCESS;
    for (int i = 0; i < pipeline->commands_count; i++) {
        waitpid(pids[i], &status, 0);
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
            result = STATUS_ERROR;
        }
    }

    return result;
}
