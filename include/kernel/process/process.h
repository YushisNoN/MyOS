#pragma once
#ifndef PROCESS_H
#define PROCESS_H
#include "memory/address_space.h"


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
    unsigned int kernel_stack_top;
    
    //tmp
    unsigned int saved_kernel_esp;
} process_t;

#endif