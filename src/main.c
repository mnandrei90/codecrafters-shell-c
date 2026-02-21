#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include "command_completion.h"
#include "executor.h"
#include "utils.h"
#include "command.h"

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
