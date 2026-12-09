#include "kernel/process/process.h"
#include "kernel/process/scheduler.h"
#include "kernel/process/context.h"
#include "memory/pmm.h"
#include "memory/paging.h"
#include "memory/heap.h"
#include "string.h"

extern void process_start(void);

process_t *current_process = NULL;
process_t* pending_destroy = NULL;
static unsigned int next_pid = 1;

process_t *process_create(unsigned int entry_point) {
    process_t *process = kmalloc(sizeof(process_t));
    if (!process) {
        return NULL;
    }
    memset(process, 0, sizeof(process_t));

    if(address_space_create(&process->address_space) != 0) {
        kfree(process);
        return NULL;
    }

    if(address_space_map_page(&process->address_space, 0x8000, 0x8000, PAGE_WRITABLE) != 0) {
        address_space_destroy(&process->address_space);
        kfree(process);
        return NULL;
    }

    process->entry_point = entry_point;
    process->state = PROCESS_READY;
    process->pid = next_pid++;


    unsigned int stack_physical = pmm_alloc_page();
    process->kernel_stack_physical = stack_physical;
    if(!stack_physical) {
        address_space_destroy(&process->address_space);
        kfree(process);
        return NULL;
    }

    void* stack = paging_map_temporary(stack_physical);
    if(!stack) {
        pmm_free_page(stack_physical);
        address_space_destroy(&process->address_space);
        kfree(process);
        return NULL;
    }

    memset(stack, 0, PAGE_SIZE);
    paging_unmap_temporary();

    if(address_space_map_page(&process->address_space, KERNEL_STACK_BASE, stack_physical, PAGE_WRITABLE) != 0) {
        pmm_free_page(stack_physical);
        address_space_destroy(&process->address_space);
        kfree(process);
        return NULL;
    }

    if(address_space_map_page(&process->address_space, 0xB8000, 0xB8000, PAGE_WRITABLE) != 0)  {
        pmm_free_page(stack_physical);
        address_space_destroy(&process->address_space);
        kfree(process);
        return NULL;
    }

    stack = paging_map_temporary(stack_physical);
    if(!stack) {
        pmm_free_page(stack_physical);
        address_space_destroy(&process->address_space);
        kfree(process);
        return NULL;
    }

    unsigned int* stack_frame = (unsigned int*)((unsigned int)stack +  PAGE_SIZE - 52);
    for(unsigned int i = 0; i < 8; i++) {
        stack_frame[i] = 0;
    }
    stack_frame[8] = (unsigned int)process_start;
    stack_frame[9] = entry_point;
    process->saved_kernel_esp = KERNEL_STACK_BASE + PAGE_SIZE - 52;

    process->kernel_stack = KERNEL_STACK_BASE;
    process->kernel_stack_top = KERNEL_STACK_BASE + PAGE_SIZE;
    paging_unmap_temporary();
    return process;
}

static unsigned int boot_saved_esp;
void process_switch_to(process_t* process) {
    if(!process) {
        return;
    }

    unsigned int* old_esp;
    if(current_process) {
        old_esp = &current_process->saved_kernel_esp;
        if (current_process->state == PROCESS_RUNNING) {
            current_process->state = PROCESS_READY;
        }
    }
    else {
        old_esp = &boot_saved_esp;
    }

    process->state = PROCESS_RUNNING;
    current_process = process;


    context_switch(
        old_esp,
        process->saved_kernel_esp,
        process->address_space.page_directory_physical
    );
    
}

void process_exit(void) {
    if(!current_process) {
        return;
    }
    process_t* terminated = current_process;
    terminated->state = PROCESS_TERMINATED;

    process_t* next = scheduler_remove(terminated);
    pending_destroy = terminated;
    if(next) {
        process_switch_to(next);
    }

    while(1) {
        __asm__ volatile("cli; hlt");
    }
}