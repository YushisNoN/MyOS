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

    unsigned int test_virtual = 0xD0000000;
    unsigned int test_page = pmm_alloc_page();

    if (test_page && paging_map_page(test_virtual, test_page, PAGE_WRITABLE) == 0) {

        unsigned int* page_directory = (unsigned int*)PAGE_DIRECTORY;
        unsigned int* page_table = (unsigned int*)(PAGE_TABLES + 
                                (((test_virtual >> 22) & 0x3FF) * PAGE_SIZE));

        // Запрещаем запись
        if (paging_protect_page(test_virtual, 0) == 0 &&
            !(page_table[(test_virtual >> 12) & 0x3FF] & PAGE_WRITABLE)) {
            kprintf("[PAGING TEST] WRITE PROTECT OK\n");
        } else {
            kprintf("[PAGING TEST] WRITE PROTECT FAILED\n");
        }

        // Возвращаем разрешение записи
        if (paging_protect_page(test_virtual, PAGE_WRITABLE) == 0 &&
            (page_table[(test_virtual >> 12) & 0x3FF] & PAGE_WRITABLE)) {
            kprintf("[PAGING TEST] WRITE RESTORE OK\n");
        } else {
            kprintf("[PAGING TEST] WRITE RESTORE FAILED\n");
        }

        paging_unmap_page(test_virtual);
        pmm_free_page(test_page);
    }
    idt_init();

    kprintf("Testing Page Fault...\n");

    volatile unsigned int* ptr = (unsigned int*)0x40000000;
    unsigned int value = *ptr;

    kprintf("Page Fault test FAILED: %x\n", value);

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