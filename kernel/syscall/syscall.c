#include "kernel/process/process.h"
#include "kernel/syscall/syscall.h"
#include "drivers/keyboard/keyboard.h"
#include "kernel/process/scheduler.h"
#include "kernel/core/module.h"
#include "kernel/fs/ramfs.h"
#include "memory/heap.h"
#include "print.h"
#include "kernel/pit.h"

static process_t* keyboard_waiting_process = NULL;

static int copy_user_string(const char* user, char* kernel, unsigned int max_length) {
    if (!current_process || !user || !kernel || max_length == 0)
        return -1;

    for (unsigned int i = 0; i < max_length; i++) {
        if (!process_copy_from_user(current_process, &kernel[i], (unsigned int)user + i,1)) {
            return -1;
        }

        if (kernel[i] == '\0')
            return 0;
    }

    return -1;
}

static int valid_module_name(const char* name) {
    if (!name || !name[0])
        return 0;

    for (unsigned int i = 0; name[i]; i++) {
        char c = name[i];

        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
              (c >= '0' && c <= '9') ||  c == '_' || c == '-')) {
            return 0;
        }
    }

    return 1;
}

unsigned int syscall_handler(unsigned int syscall_number, unsigned int arg1) {
    switch(syscall_number) {
        case SYS_EXIT:
            process_exit();
            return 0;

        case SYS_WRITE:
            putchar((char)arg1);
            return 0;
        
        case SYS_READ: {
            int c;

            while (1) {
                keyboard_waiting_process = current_process;

                c = keyboard_buffer_pop();

                if (c >= 0) {
                    keyboard_waiting_process = NULL;
                    return c;
                }

                scheduler_block_current();
            }
        }
        case SYS_CLEAR:
            clear_screen();
            return 0;

        case SYS_UPTIME: {
            unsigned int freq = get_freq();
            if (freq == 0) {
                return 0;
            }
            return pit_get_ticks() / freq;
        }

        case SYS_MODULE_LOAD: {
            char name[32];

            if (copy_user_string((const char*)arg1, name, sizeof(name)) != 0)
                return -1;

            char path[48];
            return -1;
        }

        case SYS_MODULE_UNLOAD: {
            char name[32];

            if (copy_user_string((const char*)arg1, name, sizeof(name)) != 0)
                return -1;

            return module_unload(name);
        }
        default:
            return -1;
    }
}

void syscall_wake_reader(void) {
    if(keyboard_waiting_process) {
        scheduler_unblock(keyboard_waiting_process);
        keyboard_waiting_process = NULL;
    }
}

int syscall_reader_waiting(void) {
    return keyboard_waiting_process != NULL;
}

