#pragma once

#define CMD_BUFFER_SIZE 256
#define CMD_HISTORY_SIZE 16             // 16 последних комманд будут показаны
extern char cmd_buffer[CMD_BUFFER_SIZE];
extern int cmd_index;

extern char cmd_history[CMD_HISTORY_SIZE][CMD_BUFFER_SIZE];
extern int history_write_idx;           // куда запишется следующая строка
extern int history_total;               // сколько всего записей
extern int history_nav_offset;          // насколько отмотали назад 

int kstrcmp(const char* s1, const char* s2);
int kstrlen(const char* s);


void print_prompt(void);
void execute_command(char* cmd);

void clear_buffer();
void save_history();
void clear_line();
void cp_history_buffer(int target_index);

