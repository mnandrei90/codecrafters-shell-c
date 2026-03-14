#ifndef HISTORY_H
#define HISTORY_H

#define MAX_HISTORY 100

typedef struct {
    char *input[MAX_HISTORY];
    int count;
} history;

void store_input(char *input);
void list_history(int n);
int prev_history(int count, int key);
int next_history(int count, int key);
void free_history();

#endif
