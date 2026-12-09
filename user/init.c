#include "include/syscall.h"

void _start(void) {
    user_write('U');
    user_exit();
}