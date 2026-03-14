#include <stdio.h>
#include <stdlib.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "command_completion.h"
#include "command_pipeline.h"
#include "executor.h"
#include "history.h"

int main(int argc, char *argv[]) {
    // Flush after every printf
    setbuf(stdout, NULL);

    // Initialize history
    history_init();

    // config readline
    rl_attempted_completion_function = command_completion;

    while (true) {
        char *input = readline("$ ");
        if (!input) {
            break;
        }

        // Add to history
        history_add(input);

        command_pipeline pipeline;
        init_pipeline(input, &pipeline);

        execute_pipeline(&pipeline);

        free_pipeline(&pipeline);
        free(input);
    }

    // Save history on exit
    history_save(NULL, 'w');

    return 0;
}
