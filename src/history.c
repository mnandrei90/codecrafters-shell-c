#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "history.h"

static int inputs_added = 0;
static char *hist_env;

void history_init(void) {
    using_history();
    stifle_history(MAX_HISTORY);

    hist_env = getenv("HISTFILE");
    if (hist_env == NULL) {
        return;
    }
    
    read_history(hist_env);
}

void history_add(const char *input) {
    if (input == NULL || *input == '\0') {
        return;
    }
    
    // Don't add if same as previous command
    HIST_ENTRY *last = history_get(history_length);
    if (last != NULL && strcmp(last->line, input) == 0) {
        return;
    }
    
    add_history(input);
    inputs_added++;
}

void history_print(int n) {
    HIST_ENTRY **hist_list = history_list();
    if (hist_list == NULL) {
        return;
    }
    
    int total = history_length;
    if (total == 0) {
        return;
    }
    
    // Calculate start index
    int start = 0;
    if (n > 0 && n < total) {
        start = total - n;
    }
    
    // Print history entries
    for (int i = start; i < total; i++) {
        printf("%d  %s\n", i + 1, hist_list[i]->line);
    }
}

void history_read(const char *filename) {
    // Load history from file (ignore errors if file doesn't exist)
    read_history(filename);
}

void history_save(const char *filename, const char mode) {
    if (filename != NULL) {
        if (mode == 'w') {
            write_history(filename);
        } else if (mode == 'a') {
            append_history(inputs_added, filename);
        }
        history_truncate_file(filename, MAX_HISTORY);
        inputs_added = 0;

        return;
    } 

    if (mode == 'w') {
        write_history(hist_env);
    } else if (mode == 'a') {
        append_history(inputs_added, hist_env);
    }
    history_truncate_file(hist_env, MAX_HISTORY);
    inputs_added = 0;
}
