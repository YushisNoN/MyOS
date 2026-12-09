#include "kernel/process/process.h"
#include "kernel/syscall/syscall.h"
#include "print.h"

void syscall_handler(unsigned int syscall_number, unsigned int arg1) {
    switch(syscall_number) {
        case SYS_EXIT:
            process_exit();
            break;
        case SYS_WRITE:
            putchar((char)arg1);
            break;
    }
}