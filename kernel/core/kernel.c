#include <stdarg.h>
#include "idt.h"
#include "print.h"
#include "shell.h"
#include "pit.h"
#include "e820.h"
#include "memory_map.h"

#include "../../tests/heap_test.c"



int cursor_offset = 0;
unsigned short* video_memory = (unsigned short*) 0xB8000;
struct boot_info boot_info;


void kernel_main(struct boot_info* info) {
    
    clear_screen();
    enable_cursor(14, 15);

    kprintf("Hello from kernel!\n");
    kprintf("E820 address: %d\n", info->memory_map_address);
    kprintf("E820 entries: %d\n", info->memory_map_count);

    memory_map_parse(info);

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