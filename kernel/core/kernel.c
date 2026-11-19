#include <stdarg.h>
#include "../arch/x86/interrupts/idt.h"
#include "../../include/kernel/print.h"
#include "../shell/shell.h"

int cursor_offset = 0;
unsigned short* video_memory = (unsigned short*) 0xB8000;


void kernel_main() {
    
    clear_screen();
    enable_cursor(14, 15);

    kprintf("Hello from kernel!\n");
    kprintf("Simple math test: %d + %d = %d\n", 5, 10, 15);
    kprintf("Simple %d test\n", 0);
    kprintf("Simple negative: %d test\n", -1245);
    kprintf("\n");

    idt_init();
    kb_init();

    print_prompt();

    while(1) {
        __asm__("hlt");
    }
}