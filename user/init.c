#include "include/syscall.h"

void _start(void) {
    user_print("Hello from user mode!\n");
    while(1) {
        int c = user_read();
        if(c >= 0) {
            user_write((char) c);
            if(c == '\n') {
                user_print("\nRead test complete.\n");
                user_exit();
            }
        }
    }
}