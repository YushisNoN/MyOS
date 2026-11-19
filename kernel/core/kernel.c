#include <stdarg.h>
#include "idt.h"
#include "print.h"
#include "shell.h"
#include "pit.h"
#include "e820.h"
#include "pmm.h"

#include "../../tests/heap_test.c"


extern unsigned char __bss_start[];
extern unsigned char __bss_end[];
extern unsigned char _kernel_end[];
int cursor_offset = 0;
unsigned short* video_memory = (unsigned short*) 0xB8000;
struct boot_info boot_info; 


void kernel_main(struct boot_info* info) {

    clear_screen();
    enable_cursor(14, 15);
    volatile unsigned int* raw = (volatile unsigned int*)info->memory_map_address;

    for(unsigned int i = 0; i < info->memory_map_count; i++) {
        volatile unsigned int* entry = raw + i * 6;

        kprintf("\nENTRY %d\n", i);

        kprintf("Base low      = %d\n", entry[0]);
        kprintf("Base high     = %d\n", entry[1]);

        kprintf("Length low    = %d\n", entry[2]);
        kprintf("Length high   = %d\n", entry[3]);

        kprintf("Type          = %d\n", entry[4]);
        kprintf("Attributes    = %d\n", entry[5]);
        break;
    }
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


   // heap_test();
    //test_heap_coalescing();
   // test_partial_coalescing();
    
    print_prompt();

    while(1) {
        __asm__("hlt");
    }
}