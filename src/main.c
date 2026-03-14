#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include "command_completion.h"
#include "command_pipeline.h"
#include "executor.h"
#include "history.h"

int main(int argc, char *argv[]) {
    // Flush after every printf
    setbuf(stdout, NULL);

    // config readline
    rl_attempted_completion_function = command_completion;
    rl_bind_keyseq("\\e[A", prev_history);
    rl_bind_keyseq("\\e[B", next_history);

    while (true) {
        char *input = readline("$ ");
        if (!input) {
            break;
        }

        store_input(input);

        command_pipeline pipeline;
        init_pipeline(input, &pipeline);

        execute_pipeline(&pipeline);

        free_pipeline(&pipeline);
        free(input);
    }

    free_history();

    return 0;
}
