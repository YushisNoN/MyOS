#include <stdarg.h>

void video_print(const char* message) {
    char* video_memory = (char*) 0xB8000;
    int i = 0;
    while(message[i] != '\0') {
        video_memory[i*2] = message[i];
        video_memory[i*2+1] = 0x0F;
        i++;
    }
}

void putchar(const char symbol, int* pos) {
    
}

void kprintf(char* format, ...) {
    va_list ap;
    va_start(ap, format);

    while(*format) {
        if(*format == '%') {
            format++;
            if(*format == 'd') {
                int num = va_arg(ap, int);
            }
        } else {
            video_print(format);
        }
        format++;
    }
}

void kernel_main() {

    while(1) {
        __asm__("hlt");
    }
}