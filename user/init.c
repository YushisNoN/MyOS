#include "include/syscall.h"

void _start(void) {
    user_print("Hello from user mode!\n");
    user_exit();
}