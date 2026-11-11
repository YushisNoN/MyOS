#include <stdarg.h>

int cursor_offset = 0;

static inline void outb(unsigned short port, unsigned char val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void update_cursor(int offset) {
    int position = offset;

    outb(0x3D4, 0x0F);
    outb(0x3D5, (unsigned char)(position & 0xFF));

    outb(0x3D4, 0x0E);
    outb(0x3D5, (unsigned char)((position >> 8) & 0xFF));
}

void scroll_screen() {
    unsigned short* video_memory = (unsigned short*) 0xB8000;
    for(int i = 0; i < 24 * 80; ++i) {
        video_memory[i] = video_memory[i + 80];
    }
    for(int i = 24 * 80; i < 25*80; ++i) {
        video_memory[i] = (0x0F << 8) | ' ';
    }
    cursor_offset = 24 * 80;
}

void putchar(const char symbol) {
    if(symbol == '\n') {
        cursor_offset = (cursor_offset / 80 + 1) * 80;
        return;
    } else {
            char* video_memory = (char*) 0xB8000;
            video_memory[cursor_offset*2] = symbol;
            video_memory[cursor_offset*2+1] = 0x0F;
            cursor_offset++;
    }
    if(cursor_offset >= 2000) {
        scroll_screen();
    }
    update_cursor(cursor_offset);
}

void print_int(int num) {
    if(num == 0) {
        return;
    }
    print_int(num / 10);
    putchar('0' + (num % 10));
}

void video_print(const char* message) {
    char* video_memory = (char*) 0xB8000;
    int i = 0;
    while(message[i] != '\0') {
        putchar(message[i++]);
    }
}

void kprintf(char* format, ...) {
    va_list ap;
    va_start(ap, format);

    while(*format) {
        if(*format == '%') {
            format++;
            if(*format == 'd') {
                int num = va_arg(ap, int);
                if(num == 0) {
                    putchar('0');
                } else if(num < 0) {
                    putchar('-');
                    print_int(num*(-1));
                } else {
                    print_int(num);
                } 
            }
        }
        else {
            putchar(*format);
        }
        format++;
    }
    va_end(ap);
}

void kernel_main() {
    
    kprintf("Hello from kernel!\n");
    kprintf("Simple math test: %d + %d = %d\n", 5, 10, 15);
    kprintf("Simple %d test\n", 0);
    kprintf("Simple negative: %d test\n", -1245);

    while(1) {
        __asm__("hlt");
    }
}