#include "kernel/process/process.h"
#include "memory/pmm.h"
#include "memory/paging.h"
#include "memory/heap.h"
#include "string.h"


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

    process->entry_point = entry_point;
    process->state = PROCESS_READY;
    process->pid = next_pid++;


    unsigned int stack_physical = pmm_alloc_page();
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
    process->kernel_stack = KERNEL_STACK_BASE;
    process->kernel_stack_top = KERNEL_STACK_BASE + PAGE_SIZE;

    return process;
}