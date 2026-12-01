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
    paging_init();
    heap_init();

    idt_init();
    if(vmm_add_region(0x40000000,0x40010000,VMA_READ | VMA_WRITE) != 0) {
        kprintf("VMA registration FAILED!\n");
    }

    kprintf("\nTesting Demand Paging...\n");

    volatile unsigned int* ptr = (unsigned int*)0x40000000;

    if(paging_get_physical_address((unsigned int)ptr) != 0xFFFFFFFF) {
        kprintf("TEST FAILED: Page already mapped\n");
    } else {
        unsigned int value = *ptr;

        if(value == 0) {
            kprintf("ZERO INITIALIZATION: OK\n");
        } else {
            kprintf("ZERO INITIALIZATION: FAILED\n");
        }

        *ptr = 0x12345678;

        if(*ptr == 0x12345678) {
            kprintf("WRITE TEST: OK\n");
        } else {
            kprintf("WRITE TEST: FAILED\n");
        }

        if(paging_get_physical_address((unsigned int)ptr) != 0xFFFFFFFF) {
            kprintf("MAPPING TEST: OK\n");
        } else {
            kprintf("MAPPING TEST: FAILED\n");
        }
    }

    kprintf("\nTesting VMM Remove Region...\n");

    unsigned int free_before_remove = pmm_get_free_page_count();

    if(vmm_remove_region(0x40000000) == 0) {
        kprintf("VMA REMOVE: OK\n");
    } else {
        kprintf("VMA REMOVE: FAILED\n");
    }

    unsigned int physical = paging_get_physical_address(0x40000000);

    if(physical == 0xFFFFFFFF) {
        kprintf("UNMAPPING TEST: OK\n");
    } else {
        kprintf("UNMAPPING TEST: FAILED\n");
    }

    unsigned int free_after_remove = pmm_get_free_page_count();

    if(free_after_remove > free_before_remove) {
        kprintf("PHYSICAL PAGE RELEASE: OK\n");
    } else {
        kprintf("PHYSICAL PAGE RELEASE: FAILED\n");
    }

    pit_init(100);
    kb_init();
    
    unsigned int before = pmm_get_free_page_count();

    unsigned int page = pmm_alloc_page();

    unsigned int after_alloc = pmm_get_free_page_count();

    pmm_free_page(page);

    unsigned int after_free = pmm_get_free_page_count();

    kprintf("Before: %u\n", before);
    kprintf("After alloc: %u\n", after_alloc);
    kprintf("After free: %u\n", after_free);

    
    
    print_prompt();

    while(1) {
        __asm__("hlt");
    }
}