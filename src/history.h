#ifndef HISTORY_H
#define HISTORY_H

#define MAX_HISTORY 1000
#define HISTORY_FILE ".myshell_history"

void history_init(void);
void history_add(const char *input);
void history_print(int n);
void history_read(const char *filename);
void history_save(const char *filename, const char mode);

#endif
