#include <stdarg.h>
#include "idt.h"
#include "print.h"
#include "shell.h"
#include "pit.h"
#include "e820.h"
#include "memory/pmm.h"
#include "memory/heap.h"
#include "memory/paging.h"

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

    unsigned int test_page = pmm_alloc_page();

    if (!test_page) {
        kprintf("[PAGING TEST] PMM allocation failed\n");
    }
    else {
        unsigned int test_virtual = 0xD0000000;

        int result = paging_map_page(
            test_virtual,
            test_page,
            PAGE_WRITABLE
        );

        if (result != 0) {
            kprintf("[PAGING TEST] Mapping failed\n");
        }
        else {
            volatile unsigned int* ptr =
                (volatile unsigned int*)test_virtual;

            *ptr = 0x12345678;

            if (*ptr == 0x12345678) {
                kprintf("[PAGING TEST] Mapping OK\n");
            }
            else {
                kprintf("[PAGING TEST] Read/write failed\n");
            }
            if (paging_unmap_page(test_virtual) == 0)
                kprintf("[PAGING TEST] Unmap OK\n");
            else
                kprintf("[PAGING TEST] Unmap FAILED\n");
        }
    }


    idt_init();
    pit_init(100);
    kb_init();
    heap_init();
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