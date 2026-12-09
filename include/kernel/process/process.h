#pragma once
#ifndef PROCESS_H
#define PROCESS_H
#include "memory/address_space.h"
#include "memory/pmm.h"

#define KERNEL_STACK_BASE 0xC0401000
#define KERNEL_STACK_SIZE PAGE_SIZE
#define KERNEL_STACK_SLOT (2 * PAGE_SIZE)

typedef enum {
    PROCESS_READY,      // 0
    PROCESS_RUNNING,    // 1
    PROCESS_BLOCKED,    // 2
    PROCESS_TERMINATED  // 3
} process_state_t;

typedef struct process {
    unsigned int pid;
    process_state_t state;
    address_space_t address_space;
    unsigned int kernel_stack;
    unsigned int kernel_stack_physical;
    unsigned int kernel_stack_top;
    unsigned int entry_point;
    //tmp
    unsigned int saved_kernel_esp;

    struct process* next;
} process_t;


process_t *process_create(unsigned int entry_point);
extern process_t *current_process;

void process_switch_to(process_t *process);
void process_exit(void);
#endif