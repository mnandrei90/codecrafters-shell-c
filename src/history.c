#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include "history.h"

static history input_history = {0};
static int history_pointer = -1;

void store_input(char *input) {
    input_history.input[input_history.count++] = strdup(input);
    history_pointer = -1;
}

void list_history(int n) {
    if (input_history.count == 0 || n >= input_history.count) {
        return;
    }

    int start = n < 0 ? 0 : input_history.count - n;
    for (int i = start; i < input_history.count; i++) {
        if (i < n) {
            continue;
        }
        printf("%d  %s\n", i + 1, input_history.input[i]);
    }
}

int prev_history(int count, int key) {
    if (input_history.count == 0) {
        return 0;
    }

    if (history_pointer < input_history.count - 1) {
        history_pointer++;
        int idx = input_history.count - history_pointer - 1;
        rl_replace_line(input_history.input[idx], 0);
        rl_point = rl_end;
        rl_redisplay();
    }

    return 0;
}

int next_history(int count, int key) {
    if (history_pointer > 0) {
        history_pointer--;
        int idx = input_history.count - 1 - history_pointer;
        rl_replace_line(input_history.input[idx], 0);
        rl_point = rl_end;
        rl_redisplay();
    } else if (history_pointer == 0) {
        history_pointer = -1;
        rl_replace_line("", 0);
        rl_redisplay();
    }

    return 0;
}

void free_history() {
    if (input_history.count == 0) {
        return;
    }

    for (int i = 0; i < input_history.count; i++) {
        if (input_history.input[i] != NULL) {
            free(input_history.input[i]);
        }
    }
}
