#include <stdarg.h>
#include "idt.h"
#include "print.h"
#include "shell.h"
#include "pit.h"
#include "e820.h"
#include "memory/pmm.h"
#include "memory/heap.h"
#include "memory/paging.h"
#include "memory/vmm.h"
#include "kernel/process/process.h"

extern unsigned char __bss_start[];
extern unsigned char __bss_end[];
extern unsigned char _kernel_end[];

int cursor_offset = 0;
unsigned short* video_memory = (unsigned short*) 0xB8000;
struct boot_info boot_info; 


void test_process(void) {
    volatile unsigned short* vga = (volatile unsigned short*) 0xB8000;
    vga[0] = 0x0F50;
    while(1) {
        unsigned int ticks = pit_get_ticks();
        vga[1] = 0x0F00 | ('0' + ((ticks / 100) % 10));
        vga[2] = 0x0F00 | ('0' + ((ticks / 10) % 10));
        vga[3] = 0x0F00 | ('0' + (ticks % 10));
        __asm__ volatile("hlt");
    }
}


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
    paging_init();
    heap_init();

    idt_init();
    if(vmm_add_region(0x40000000,0x40010000,VMA_READ | VMA_WRITE) != 0) {
        kprintf("VMA registration FAILED!\n");
    }

    pit_init(100);


    //kb_init();
    //sti();
    unsigned int before = pmm_get_free_page_count();
    unsigned int page = pmm_alloc_page();
    unsigned int after_alloc = pmm_get_free_page_count();
    pmm_free_page(page);
    unsigned int after_free = pmm_get_free_page_count();

    kprintf("Before: %u\n", before);
    kprintf("After alloc: %u\n", after_alloc);
    kprintf("After free: %u\n", after_free);

    process_t* process = process_create((unsigned int)test_process);
    if(process) {
        process_switch_to(process);
    }
    
    print_prompt();

    while(1) {
        __asm__("hlt");
    }
}