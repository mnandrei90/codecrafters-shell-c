#include <ctype.h>
#include <string.h>
#include "command_pipeline.h"
#include "command.h"
#include "utils.h"

char *trim(char *str) {
    if (!str) return NULL;

    // Skip leading whitespace
    while (isspace((unsigned char)*str))
        str++;

    if (*str == '\0')
        return str;

    // Trim trailing
    char *end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end))
        end--;

    end[1] = '\0';
    return str;
}


return_status extract_command_inputs(char *input, char **command_inputs, unsigned short *count) {
    if (input == NULL || command_inputs == NULL || count == NULL) {
        return STATUS_ERROR;
    }

    *count = 0;
    char *cmd_input;
    while ((cmd_input = strsep(&input, "|")) != NULL) {
        char *trimmed_input = trim(cmd_input);
        if (*trimmed_input != '\0' && *count < MAX_COMMANDS) {
            command_inputs[*count] = trimmed_input;
            (*count)++;
        }
    }

    return STATUS_SUCCESS;
}

return_status init_pipeline(char *input, command_pipeline *pipeline) {
    if (pipeline == NULL) {
        return STATUS_ERROR;
    }

    char *cmd_inputs[MAX_COMMANDS];
    unsigned short count;
    extract_command_inputs(input, cmd_inputs, &count);

    pipeline->commands_count = 0;
    for (int i = 0; i < count; i++) {
        if (i >= MAX_COMMANDS) {
            break;
        }

        command cmd;
        if (parse_command(cmd_inputs[i], &cmd) == STATUS_ERROR) {
            break;
        }

        pipeline->commands[pipeline->commands_count++] = cmd;
    }

    return STATUS_SUCCESS;
}

void free_pipeline(command_pipeline *pipeline) {
    if (pipeline == NULL) {
        return;
    }

    for (int i = 0; i < pipeline->commands_count; i++) {
        free_command(&pipeline->commands[i]);
    }
}
