#ifndef HISTORY_H
#define HISTORY_H

#define MAX_HISTORY 100

typedef struct {
    char *input[MAX_HISTORY];
    int count;
} history;

void store_input(char *input);
void list_history(int n);
void free_history();

#endif
