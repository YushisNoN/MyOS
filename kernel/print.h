#pragma once


void update_cursor(int offset);
void scroll_screen(void);
void putchar(const char symbol);
void print_int(int num);
void video_print(const char* message);
void kprintf(char* format, ...);
void clear_screen(void);