#include "kernel/process/process.h"
#include "kernel/syscall/syscall.h"
#include "drivers/keyboard/keyboard.h"
#include "kernel/process/scheduler.h"
#include "print.h"

static process_t* keyboard_waiting_process = NULL;

unsigned int syscall_handler(unsigned int syscall_number, unsigned int arg1) {
    switch(syscall_number) {
        case SYS_EXIT:
            process_exit();
            return 0;

        case SYS_WRITE:
            putchar((char)arg1);
            return 0;
        
        case SYS_READ:
            int c = keyboard_buffer_pop();
            if(c >= 0) {
                return c;
            }
            keyboard_waiting_process = current_process;
            scheduler_block_current();

            return keyboard_buffer_pop();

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