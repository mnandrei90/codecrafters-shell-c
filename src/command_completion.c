#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <readline/readline.h>
#include "command_completion.h"
#include "builtins.h"
#include "utils.h"

#define MAX_PATH_DIRS 100

void get_env_paths(char **path_dirs, int *pc) {
    // executables
    const char *path_env = getenv("PATH");
    if (path_env == NULL) {
        return;
    }

    char path_env_copy[PATH_MAX];
    char path[PATH_MAX];
    strncpy(path_env_copy, path_env, PATH_MAX - 1);
    path_env_copy[PATH_MAX - 1] = '\0';

    *pc = 0;
    char *path_ptr = path_env_copy;
    const char *path_token = strsep(&path_ptr, PATH_LIST_SEP);
    while (path_token != NULL) {
        if (*path_token != '\0' && *pc < MAX_PATH_DIRS) {
            path_dirs[*pc] = strdup(path_token);
            if (path_dirs[*pc] == NULL) {
                perror("strdup");
                return;
            }
            (*pc)++;
        }
        path_token = strsep(&path_ptr, PATH_LIST_SEP);
    }
}

char *command_generator(const char *text, int state) {
    static int builtin_idx, path_dir_idx, len;
    static DIR *current_dir;
    static char *path_dirs[MAX_PATH_DIRS];
    static int path_count = 0;
    static bool paths_initialized = false;

    if (!state) {
        builtin_idx = 0;
        path_dir_idx = 0;
        len = strlen(text);
        current_dir = NULL;

        if (!paths_initialized) {
            get_env_paths(path_dirs, &path_count);
            paths_initialized = true;
        }
    }

    while (builtin_idx < BUILTIN_COMMANDS_COUNT) {
        const char *cmd_name = BUILTIN_COMMANDS[builtin_idx].name;
        builtin_idx++;
        if (strncmp(cmd_name, text, len) == 0) {
            return strdup(cmd_name);
        }
    }

    if (builtin_idx >= BUILTIN_COMMANDS_COUNT && path_count > 0) {
        while (path_dir_idx < path_count) {
            if (current_dir == NULL) {
                current_dir = opendir(path_dirs[path_dir_idx]);
                if (current_dir == NULL) {
                    path_dir_idx++;
                    continue;
                }
            }

            struct dirent *entry;
            while ((entry = readdir(current_dir)) != NULL) {
                if (strncmp(entry->d_name, text, len) == 0) {
                    char full_path[PATH_MAX];
                    snprintf(full_path, PATH_MAX, "%s%s%s",
                            path_dirs[path_dir_idx], PATH_SEP, entry->d_name);

                    if (access(full_path, X_OK) == 0) {
                        return strdup(entry->d_name);
                    }
                }
            }

            closedir(current_dir);
            current_dir = NULL;
            path_dir_idx++;
        }
    }

    return NULL; // no match
}

char **command_completion(const char *text, int start, int end) {
    // Don't use default filename completion
    rl_attempted_completion_over = 1;

    // if completing the first word
    if (start == 0) {
        return rl_completion_matches(text, command_generator);
    }

    return NULL; // use default filename completion
}
