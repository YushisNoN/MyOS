#include "shell.h"
#include "print.h"
#include "pit.h"
#include "../../tests/heap_test.c"
#include "../../tests/pmm_test.c"
char cmd_buffer[CMD_BUFFER_SIZE];
int cmd_index = 0;

char cmd_history[CMD_HISTORY_SIZE][CMD_BUFFER_SIZE];

int history_write_idx = 0;
int history_total = 0;
int history_nav_offset = 0;

int kstrcmp(const char* s1, const char* s2) {
    while(*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(const unsigned char*)s1 - *(const unsigned char*)s2;
}

int kstrlen(const char* s) {
    int length = 0;
    while(*s) {
        s++;
        length++;
    }
    return length;
}

void print_prompt(void) {
    kprintf("> ");
    prompt_limit = cursor_offset;
    cmd_index = 0;

    update_cursor(cursor_offset);
}

void cmd_uptime(void) {
    unsigned int freq = get_freq();
    unsigned int ticks = pit_get_ticks();
    if(freq == 0) {
        kprintf("PIT is not initialized\n");
        return;
    }
    kprintf("System Uptime: %d sec, %d mil\n", ticks / freq, (ticks % freq) * 1000 / freq);
}


void execute_command(char* cmd) {
    if (kstrcmp(cmd, "") == 0) {
    } 
    else if (kstrcmp(cmd, "help") == 0) {
        kprintf("Available commands: help, clear, about, uptime\n");
    } 
    else if (kstrcmp(cmd, "clear") == 0) {
        clear_screen();
        cursor_offset = 0;
    } 
    else if (kstrcmp(cmd, "about") == 0) {
        kprintf("MyOS 32-bit x86 custom kernel for OS cource at ITMO\n");
    } else if(kstrcmp(cmd, "uptime") == 0) {
        cmd_uptime();
    } else if(kstrcmp(cmd, "heap_test1") == 0) {
        heap_test();
    }
    else if(kstrcmp(cmd, "heap_test2") == 0) {
        test_heap_coalescing();
    }
    else if(kstrcmp(cmd, "heap_test3") == 0) {
        heap_test();
    } 
    else if(kstrcmp(cmd, "heap_test4") == 0) {
        test_partial_coalescing();
    }
    else if(kstrcmp(cmd, "pmm_test1") == 0) {
        test_pmm_allocation();
    } else if(kstrcmp(cmd, "pmm_test2") == 0) {
        test_multiple_allocations();
    }
    else if(kstrcmp(cmd, "pmm_test3") == 0) {
        test_memory_access();
    }
    else if(kstrcmp(cmd, "pmm_test4") == 0) {
        test_page_reuse();
    }
    else if(kstrcmp(cmd, "pmm_test5") == 0) {
        test_invalid_free();
    }
    else if(kstrcmp(cmd, "pmm_test6") == 0) {
        test_repeated_allocations();
    }
    else {
        kprintf("Unknown command: ");
        kprintf(cmd); 
        kprintf("\n");
    }

}

// clear cmd buffer
void clear_buffer() {
    while(cmd_index > 0) {
        cmd_buffer[cmd_index--] = ' ';
    }
    cmd_index = 0;
}

void clear_line() {
    while(cmd_index > 0) {
        putchar('\b');
        cmd_index--;
    }
    cmd_index = 0;
}

void save_history() {
    for(int i = 0; i < cmd_index; ++i) {
        cmd_history[history_write_idx][i] = cmd_buffer[i];
    }
    cmd_history[history_write_idx][cmd_index] = '\0';
    if(history_total < CMD_HISTORY_SIZE)
    {
        history_total++;
    }
    history_nav_offset = 0;
    history_write_idx = (history_write_idx + 1) % CMD_HISTORY_SIZE;
}

void cp_history_buffer(int target_index) {
    int size = kstrlen(cmd_history[target_index]);
    for(int i = 0; i < size; ++i) {
        cmd_buffer[i] = cmd_history[target_index][i];
    }
    cmd_buffer[size] = '\0';
}