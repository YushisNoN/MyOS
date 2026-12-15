#pragma once

#define SYS_EXIT          1
#define SYS_WRITE         2
#define SYS_READ          3
#define SYS_CLEAR         4
#define SYS_UPTIME        5
#define SYS_MODULE_LOAD   6
#define SYS_MODULE_UNLOAD 7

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

static inline int user_read(void) {
    int result;
    __asm__ volatile("int $0x80": "=a"(result): "a"(SYS_READ): "memory");
    return result;
}

static inline void user_clear(void) {
    __asm__ volatile("int $0x80":: "a"(SYS_CLEAR): "memory");
}

static inline unsigned int user_uptime(void) {
    unsigned int result;
    __asm__ volatile("int $0x80": "=a"(result): "a"(SYS_UPTIME): "memory");
}

static inline int user_module_load(const char* name) {
    int result;
    __asm__ volatile("int $0x80": "=a"(result): "a"(SYS_MODULE_LOAD), "b"((unsigned int)name): "memory");
    return result;
}

static inline int user_module_unload(const char* name) {
    int result;
    __asm__ volatile("int $0x80": "=a"(result): "a"(SYS_MODULE_UNLOAD), "b"((unsigned int)name): "memory");
    return result;
}