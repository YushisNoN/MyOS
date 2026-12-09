#include "include/syscall.h"
#include "shell.h"

#define INPUT_BUFFER_SIZE       128

void _start(void) {
    char input[INPUT_BUFFER_SIZE];
    unsigned int index = 0;
    user_print("MyOS> ");
    while(1) {
        int c = user_read();
        if(c < 0) {
            continue;
        }

        if(c == '\b') {
            if(index > 0) {
                index--;
                user_write('\b');
                user_write(' ');
                user_write('\b');
            }
            continue;
        }

        if(c == '\n') {
            user_write('\n');
            input[index] = '\0';
            shell_execute(input);
            
            index = 0;
            user_print("MyOS> ");
            continue;
        }

        if(index < INPUT_BUFFER_SIZE - 1) {
            input[index++] = (char)c;
            user_write((char)c);
        }
    }
}