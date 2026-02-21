#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include "builtins.h"
#include "executor.h"
#include "utils.h"
#include "command.h"

char *command_generator(const char *text, int state) {
    static int idx, len;
    if (!state) {
        idx = 0;
        len = strlen(text);
    }

    while (idx < BUILTIN_COMMANDS_COUNT) {
        const char *cmd_name = BUILTIN_COMMANDS[idx].name;
        idx++;
        if (strncmp(cmd_name, text, len) == 0) {
            return strdup(cmd_name);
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

int main(int argc, char *argv[]) {
    // Flush after every printf
    setbuf(stdout, NULL);

    // config readline
    rl_attempted_completion_function = command_completion;

    while (true) {
        char *input = readline("$ ");
        if (!input) {
            break;
        }

        command cmd;
        if (parse_command(input, &cmd) == STATUS_ERROR) {
            break;
        }

        execute_command(&cmd);
        free_command(&cmd);

        free(input);
    }

    return 0;
}
