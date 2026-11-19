#include <stdarg.h>
#include "idt.h"
#include "print.h"
#include "shell.h"
#include "pit.h"
#include "e820.h"
#include "pmm.h"
#include "heap.h"


extern unsigned char __bss_start[];
extern unsigned char __bss_end[];
extern unsigned char _kernel_end[];

int cursor_offset = 0;
unsigned short* video_memory = (unsigned short*) 0xB8000;
struct boot_info boot_info; 


void kernel_main(struct boot_info* info) {

    clear_screen();
    enable_cursor(14, 15);
    kprintf("Hello from Kernel!\n");
    if(!pmm_init(info)) {
        kprintf("PMM initialization failed!\n");

        while(1) {
            __asm__("hlt");
        }
    }

    kprintf("PMM initialized!\n");

    idt_init();
    pit_init(100);
    kb_init();
    heap_init();
    
    print_prompt();

    while(1) {
        __asm__("hlt");
    }
}