#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "history.h"

static history input_history = {0};

void store_input(char *input) {
    input_history.input[input_history.count++] = strdup(input);
}

void list_history() {
    if (input_history.count == 0) {
        return;
    }

    for (int i = 0; i < input_history.count; i++) {
        printf("%d  %s\n", i + 1, input_history.input[i]);
    }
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
