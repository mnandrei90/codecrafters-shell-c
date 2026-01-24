#include <stdio.h>
#include <string.h>
#include <stdbool.h>

typedef enum {
    STATUS_SUCCESS,
    STATUS_ERROR
} return_status;

typedef enum {
    UNKNOWN,
    BUILTIN,
    EXEC
} command_type;

typedef struct {
    char *name;
    char *args;
    bool is_valid;
    command_type type;
} command;

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr)[0])
const char* const BUILTIN_COMMANDS[] = {"exit", "echo", "type"};

bool is_builtin(char *command_name) {
    if (command_name == NULL) {
        return false;
    }

    for (int i = 0; i < ARRAY_SIZE(BUILTIN_COMMANDS); i++) {
        if (strcmp(command_name, BUILTIN_COMMANDS[i]) == 0) {
            return true;
        }
    }

    return false;
}

return_status create_command(char *input, command *input_command) {
    if (input == NULL || input_command == NULL) {
        return STATUS_ERROR;
    }

    char *space = strchr(input, ' ');
    if (space == NULL) {
        input_command->name = input;
        input_command->args = NULL;
    } else {
        *space = '\0';
        input_command->name = input;
        input_command->args = space + 1;
    }

    input_command->is_valid = false;
    input_command->type = UNKNOWN;

    if (is_builtin(input_command->name)) {
        input_command->is_valid = true;
        input_command->type = BUILTIN;
    }

    return STATUS_SUCCESS;
}

int main(int argc, char *argv[]) {
    // Flush after every printf
    setbuf(stdout, NULL);

    while (true) {
        printf("$ ");

        char intput[1024];
        char *input_ret = fgets(intput, sizeof(intput), stdin);
        if (input_ret == NULL) {
            break;
        }

        bool command_found = false;

        intput[strcspn(intput, "\n")] = '\0';

        command input_command;
        return_status rs = create_command(intput, &input_command);
        if (rs == STATUS_ERROR) {
            break;
        }

        // exit builtin
        if (strcmp(input_command.name, "exit") == 0) {
            break;
        }

        // echo builtin
        if (strcmp(input_command.name, "echo") == 0) {
            if (input_command.args == NULL) {
                printf("\n");
            } else {
                printf("%s\n", input_command.args);
            }
        }

        // type builtin
        if (strcmp(input_command.name, "type") == 0) {
            if (input_command.args == NULL) {
                printf(": not found\n");
            } else if (is_builtin(input_command.args)) {
                printf("%s is a shell builtin\n", input_command.args);
            } else {
                printf("%s: not found\n", input_command.args);
            }
        }

        if (input_command.is_valid == false) {
            printf("%s: command not found\n", intput);
        }
    }

    return 0;
}
