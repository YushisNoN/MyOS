#define SYS_EXIT    1

static inline void user_exit(void) {
    __asm__ volatile ("int $0x80" :: "a"(SYS_EXIT) : "memory");
}

void _start(void) {
    volatile unsigned short* vga = (volatile unsigned short*)0xB8000;

    vga[10] = 0x0F55;
    user_exit();
}