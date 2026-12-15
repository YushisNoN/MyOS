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
#include "kernel/gdt/tss.h"
#include "kernel/core/module.h"
#include "kernel/core/symbols.h"
#include "kernel/fs/ramfs.h"
#include "kernel/fs/vfs.h"

extern unsigned char __bss_start[];
extern unsigned char __bss_end[];
extern unsigned char _kernel_end[];

extern unsigned char _binary_user_elf_start[];
extern unsigned char _binary_user_elf_end[];

extern unsigned char _binary_demo_ko_start[];
extern unsigned char _binary_demo_ko_end[];

extern kernel_module_t demo_module;

int cursor_offset = 0;
unsigned short* video_memory = (unsigned short*) 0xB8000;
struct boot_info boot_info; 

static int install_builtin_modules(void) {
    vfs_node_t* root = ramfs_root();
    if (!root) return -1;

    vfs_node_t* directory = ramfs_create_directory(root, "modules");
    if (!directory) return -1;

    vfs_node_t* file = ramfs_create_file(directory, "demo.ko");
    if (!file) return -1;

    unsigned int size =
        (unsigned int)(_binary_demo_ko_end - _binary_demo_ko_start);

    if (vfs_write(file, 0, _binary_demo_ko_start, size) != (int)size)
        return -1;

    return 0;
}

void kernel_main(struct boot_info* info) {
    tss_init();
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

    if (ramfs_init() != 0) {
        kprintf("RAMFS initialization failed!\n");
        while (1) {
            __asm__ volatile("hlt");
        }
    }

    if (ramfs_init() != 0) {
        kprintf("RAMFS init failed\n");
        return;
    }

    if (install_builtin_modules() != 0) {
        kprintf("Module installation failed\n");
        return;
    }

    pit_init(100);
    kb_init();

    symbols_init();

    symbol_register("kprintf", (unsigned int)kprintf);
    symbol_register("kmalloc", (unsigned int)kmalloc);
    symbol_register("kfree", (unsigned int)kfree);

    module_register(&demo_module);

    kprintf("\n=== MODULE TEST ===\n");
    module_list();
    kprintf("Loading: %d\n", module_load("demo"));
    module_list();

    kprintf("Unloading: %d\n", module_unload("demo"));
    module_list();

    kprintf("Reloading: %d\n", module_load("demo"));
    module_list();

    kprintf("kprintf: %u\n", symbol_find("kprintf"));
    kprintf("kmalloc: %u\n", symbol_find("kmalloc"));
    kprintf("kfree:   %u\n", symbol_find("kfree"));

    scheduler_init();
    process_t* idle = process_create_idle();
    scheduler_set_idle(idle);

    process_t* user_process = process_create_user(_binary_user_elf_start,
        (unsigned int)(_binary_user_elf_end - _binary_user_elf_start));
    process_switch_to(user_process);
    
    while(1) {
        __asm__("hlt");
    }
}