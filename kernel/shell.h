#pragma once
#define CMD_BUFFER_SIZE 256

extern char cmd_buffer[CMD_BUFFER_SIZE];
extern int cmd_index;

int kstrcmp(const char* s1, const char* s2);
void print_prompt(void);
void execute_command(char* cmd);