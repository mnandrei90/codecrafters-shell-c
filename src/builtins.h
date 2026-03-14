#ifndef BUILTINS_H
#define BUILTINS_H

#include "command.h"
#include "utils.h"

typedef void (*builtin_func)(const command *cmd);
typedef struct {
    const char *name;
    bool executableInPipe;
    builtin_func exec;
} builtint_entry ;

extern const builtint_entry BUILTIN_COMMANDS[];
extern const int BUILTIN_COMMANDS_COUNT;

void builtin_exit(const command *cmd);
void builtin_echo(const command *cmd);
void builtin_type(const command *cmd);
void builtin_pwd(const command *cmd);
void builtin_cd(const command *cmd);
void builtin_history(const command *cmd);

#endif
