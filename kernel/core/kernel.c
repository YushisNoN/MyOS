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
#include "kernel/process/scheduler.h"

extern unsigned char __bss_start[];
extern unsigned char __bss_end[];
extern unsigned char _kernel_end[];

int cursor_offset = 0;
unsigned short* video_memory = (unsigned short*) 0xB8000;
struct boot_info boot_info; 


void test_process_a(void) {
    volatile unsigned short* vga = (volatile unsigned short*)0xB8000;
    vga[10] = 0x0F41;

    process_exit();
}

void test_process_b(void) {
    volatile unsigned short* vga = (volatile unsigned short*)0xB8000;
    while(1) {
        vga[10] = 0x0F42;
        __asm__ volatile("hlt");    
    }
}
void test_process_c(void) {
    volatile unsigned short* vga = (volatile unsigned short*)0xB8000;

    while (1) {
        vga[10] = 0x0F43; // C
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
    kprintf("TEMP PDE: %u\n",((unsigned int*)PAGE_DIRECTORY)[1022]);
    heap_init();

    idt_init();
    if(vmm_add_region(0x40000000,0x40010000,VMA_READ | VMA_WRITE) != 0) {
        kprintf("VMA registration FAILED!\n");
    }

    pit_init(100);
    kb_init();
    //sti();

    scheduler_init();


    process_t* process_a = process_create((unsigned int)test_process_a);

    process_t* process_b = process_create((unsigned int)test_process_b);

    process_t* process_c = process_create((unsigned int)test_process_c);

    
    scheduler_add(process_a);
    scheduler_add(process_b);
    scheduler_add(process_c);

    process_switch_to(process_a);
    //print_prompt();

    while(1) {
        __asm__("hlt");
    }
}