#include <stdio.h> // required for readline
#include <string.h>
#include <readline/readline.h>
#include "command_completion.h"
#include "builtins.h"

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
