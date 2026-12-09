#include "kernel/process/process.h"
#include "kernel/syscall/syscall.h"

void syscall_handler(unsigned int syscall_number) {
    switch(syscall_number) {
        case SYS_EXIT:
            process_exit();
            break;
    }
}