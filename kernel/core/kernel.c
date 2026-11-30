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

    if (paging_get_physical_address(test_virtual) != 0xFFFFFFFF)
    {
        kprintf("[PAGING TEST] Virtual address already mapped!\n");
    }
    else
    {
        unsigned int test_page = pmm_alloc_page();

        if (!test_page)
        {
            kprintf("[PAGING TEST] PMM allocation FAILED\n");
        }
        else
        {
            // 1. Отображаем физическую страницу
            if (paging_map_page(test_virtual, test_page, PAGE_WRITABLE) != 0)
            {
                kprintf("[PAGING TEST] MAP FAILED\n");
                pmm_free_page(test_page);
            }
            else
            {
                kprintf("[PAGING TEST] MAP OK\n");

                // 2. Проверяем запись и чтение
                volatile unsigned int* ptr =
                    (volatile unsigned int*)test_virtual;

                *ptr = 0x12345678;

                if (*ptr == 0x12345678)
                    kprintf("[PAGING TEST] READ/WRITE OK\n");
                else
                    kprintf("[PAGING TEST] READ/WRITE FAILED\n");

                // 3. Проверяем получение физического адреса
                unsigned int physical =
                    paging_get_physical_address(test_virtual);

                if (physical == test_page)
                    kprintf("[PAGING TEST] GET PHYSICAL OK\n");
                else
                    kprintf("[PAGING TEST] GET PHYSICAL FAILED\n");

                // 4. Удаляем отображение
                if (paging_unmap_page(test_virtual) == 0)
                {
                    kprintf("[PAGING TEST] UNMAP OK\n");

                    // Физическую страницу теперь можно освободить
                    pmm_free_page(test_page);
                }
                else
                {
                    kprintf("[PAGING TEST] UNMAP FAILED\n");
                }
            }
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