#include "shell.h"
#include "print.h"

char cmd_buffer[CMD_BUFFER_SIZE];
int cmd_index = 0;

int kstrcmp(const char* s1, const char* s2) {
    while(*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

void print_prompt(void) {
    kprintf("User: ");
    prompt_limit = cursor_offset;
    cmd_index = 0;

    update_cursor(cursor_offset);
}

void execute_command(char* cmd) {
    if (kstrcmp(cmd, "") == 0) {
    } 
    else if (kstrcmp(cmd, "help") == 0) {
        kprintf("Available commands: help, clear, about\n");
    } 
    else if (kstrcmp(cmd, "clear") == 0) {
        clear_screen();
        cursor_offset = 0;
    } 
    else if (kstrcmp(cmd, "about") == 0) {
        kprintf("MyOS 32-bit x86 custom kernel for OS cource at ITMO\n");
    } 
    else {
        kprintf("Unknown command: ");
        kprintf(cmd); 
        kprintf("\n");
    }
}
