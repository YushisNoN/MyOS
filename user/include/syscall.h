#pragma once

#define SYS_EXIT    1
#define SYS_WRITE   2

static inline void user_exit(void) {
    __asm__ volatile ("int $0x80":: "a"(SYS_EXIT): "memory");
}

static inline void user_write(char c) {
    __asm__ volatile ("int $0x80":: "a"(SYS_WRITE), "b"((unsigned int)c): "memory");
}

static inline void user_print(const char* str) {
    while(*str) {
        user_write(*str++);
    }
}