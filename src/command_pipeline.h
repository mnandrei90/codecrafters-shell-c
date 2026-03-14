#ifndef COMMAND_PIPELINE_H
#define COMMAND_PIPELINE_H

#include "command.h"
#include "utils.h"

#define MAX_COMMANDS 20

typedef struct {
    command commands[MAX_COMMANDS];
    unsigned short commands_count;
} command_pipeline;

return_status init_pipeline(char *input, command_pipeline *pipeline);
void free_pipeline(command_pipeline *pipeline);

#endif
