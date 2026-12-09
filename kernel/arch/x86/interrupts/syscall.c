#include "kernel/process/process.h"

void syscall_handler(unsigned int syscall_number) {
    if(syscall_number == 1) {
        process_exit();
    }
}