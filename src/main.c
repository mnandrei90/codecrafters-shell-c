#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include "command_completion.h"
#include "command_pipeline.h"
#include "executor.h"
#include "utils.h"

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

        command_pipeline pipeline;
        init_pipeline(input, &pipeline);

        if (execute_pipeline(&pipeline) == STATUS_ERROR) {
            printf("Error executing the given commands\n");
        }

        free_pipeline(&pipeline);
        free(input);
    }

    return 0;
}
