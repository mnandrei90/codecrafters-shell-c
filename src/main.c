#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int main(int argc, char *argv[]) {
    // Flush after every printf
    setbuf(stdout, NULL);

    while (true) {
        printf("$ ");

        char command[1024];
        char *input_ret = fgets(command, sizeof(command), stdin);
        if (input_ret == NULL) {
            break;
        }

        bool command_found = false;

        command[strcspn(command, "\n")] = '\0';

        // exit builtin
        if (strcmp(command, "exit") == 0) {
            command_found = true;
            break;
        }

        // echo builtin
        if (strncmp(command, "echo ", 5) == 0) {
            command_found = true;
            printf("%s\n", &command[5]);
        } else if (strcmp(command, "echo") == 0) {
            command_found = true;
            printf("\n");
        }

        if (command_found == false) {
            printf("%s: command not found\n", command);
        }
    }

    return 0;
}
