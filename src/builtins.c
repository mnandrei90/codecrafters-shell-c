#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "builtins.h"
#include "command.h"
#include "history.h"

#ifdef _WIN32
    #include <windows.h>
    #include <direct.h>
    #ifndef PATH_MAX
        #define PATH_MAX MAX_PATH
    #endif
    #define getcwd _getcwd
    #define chdir _chdir
#else
    #include <limits.h>
    #include <unistd.h>
    #ifndef PATH_MAX
        #define PATH_MAX 4096
    #endif
#endif

const builtint_entry BUILTIN_COMMANDS[] = {
    {"exit", false, builtin_exit},
    {"echo", true, builtin_echo},
    {"type", true, builtin_type},
    {"pwd", true, builtin_pwd},
    {"cd", false, builtin_cd},
    {"history", true, builtin_history}
};
const int BUILTIN_COMMANDS_COUNT = sizeof(BUILTIN_COMMANDS) / sizeof(BUILTIN_COMMANDS[0]);

void builtin_exit(const command *cmd) {
    history_save(NULL, 'w');
    exit(0);
}

void redirect_echo_stdout(const command *cmd) {
    int write_limit = cmd->redirect_stdout_pos;
    if (write_limit < 2) {
        return;
    }

    char *out_path = cmd->args[cmd->argc - 1];
    char *mode = cmd->redirect_append ? "a" : "w";
    FILE *fp = fopen(out_path, mode);
    if (fp == NULL) {
        perror("fopen");
        return;
    }

    if (cmd->args == NULL) {
        if(fprintf(fp, "\n") < 0) {
            perror("fprintf");
        }
    } else {
        bool continue_writing = true;
        if(fprintf(fp, "%s", cmd->args[1]) < 0) {
            perror("fprintf");
            continue_writing = false;
        }
        if (continue_writing) {
            for (int i = 2; i < write_limit; i++) {
                if(fprintf(fp, " %s", cmd->args[i]) < 0) {
                    perror("fprintf");
                    break;
                }
            }
            if(fprintf(fp, "\n") < 0) {
                perror("fprintf");
            }
        }
    }

    if (fclose(fp) != 0) {
        perror("fclose");
        return;
    }
}

void redirect_echo_stderr(const command *cmd) {
    int write_limit = cmd->redirect_stderr_pos;
    if (write_limit < 2) {
        return;
    }

    char *out_path = cmd->args[cmd->argc - 1];
    char *mode = cmd->redirect_append ? "a" : "w";
    FILE *fp = fopen(out_path, mode);
    if (fp == NULL) {
        perror("fopen");
        return;
    }

    if (fclose(fp) != 0) {
        perror("fclose");
        return;
    }

    printf("%s", cmd->args[1]);
    for (int i = 2; i < write_limit; i++) {
        printf(" %s", cmd->args[i]);
    }
    printf("\n");

}

void builtin_echo(const command *cmd) {
    if (cmd->redirect_stdout_pos > -1) {
        redirect_echo_stdout(cmd);
    } else if (cmd->redirect_stderr_pos > -1) {
        redirect_echo_stderr(cmd);
    } else {
        if (cmd->args == NULL) {
            printf("\n");
        } else {
            printf("%s", cmd->args[1]);
            for (int i = 2; i < cmd->argc; i++) {
                printf(" %s", cmd->args[i]);
            }
            printf("\n");
        }
    }
    fflush(stdout); // needed for pipes
}

void builtin_type(const command *cmd) {
    if (cmd->args == NULL || cmd->argc < 2) {
        printf(": not found\n");
        return;
    } 

    command temp_cmd = {0};
    temp_cmd.name = cmd->args[1];

    if (is_builtin(temp_cmd.name)) {
        printf("%s is a shell builtin\n", temp_cmd.name);
        return;
    }

    if (is_executable(&temp_cmd)) {
        printf("%s is %s\n", temp_cmd.name, temp_cmd.path);
        return;
    }

    printf("%s: not found\n", cmd->args[1]);
}

void builtin_pwd(const command *cmd) {
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == NULL) {
        perror("getcwd");
    }

    printf("%s\n", cwd);
}

void builtin_cd(const command *cmd) {
    char *path = cmd->args[1];

    if (path == NULL || *path == '\0' || *path == '~') {
        path = getenv("HOME");
        if (path == NULL) {
            printf("cd: /home: No such file or directory\n");
        }
    }

    if (chdir(path) != 0) {
        printf("cd: %s: No such file or directory\n", path);
    }
}

void builtin_history(const command *cmd) {
    int last_n = -1;
    if (cmd->argc > 1) {
        char *endptr;
        long val = strtol(cmd->args[1], &endptr, 10);
        if (*endptr == '\0' && val >= 0) {
            last_n = (int)val;
        }

        if (cmd->argc > 2) {
            if (strcmp(cmd->args[1], "-r") == 0) {
                history_read(cmd->args[2]);
                return;
            }
            if (strcmp(cmd->args[1], "-w") == 0) {
                history_save(cmd->args[2], 'w');
                return;
            }
            if (strcmp(cmd->args[1], "-a") == 0) {
                history_save(cmd->args[2], 'a');
                return;
            }
        }
    }

    history_print(last_n);
}
