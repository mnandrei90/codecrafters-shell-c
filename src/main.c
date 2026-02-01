#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "executor.h"
#include "utils.h"
#include "command.h"


int main(int argc, char *argv[]) {
    // Flush after every printf
    setbuf(stdout, NULL);

    while (true) {
        printf("$ ");

        char input[1024];
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        input[strcspn(input, "\n")] = '\0';

        command cmd;
        if (parse_command(input, &cmd) == STATUS_ERROR) {
            break;
        }

        execute_command(&cmd);

        if (cmd.args != NULL) {
            free(cmd.args);
        }
    }

    return 0;
}
