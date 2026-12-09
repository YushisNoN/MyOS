#include "kernel/process/scheduler.h"
#include "memory/heap.h"
#include "structs.h"
#define SCHEDULER_QUANTUM   5


static process_t* process_queue = NULL;
static process_t* current = NULL;
static process_t* pending_destroy = NULL;
extern process_t* current_process;
static unsigned int quantum_counter = 0;
void process_switch_to(process_t* process);
extern process_t* pending_destroy;


void scheduler_init(void) {
    process_queue = NULL;
    current_process = NULL;
}

void scheduler_add(process_t* process) {
    if(!process) {
        return;
    }

    process->next = NULL;
    if(!process_queue) {
        process_queue = process;
        process->next = process;
        return;
    }

    process_t* tail = process_queue;
    while(tail->next != process_queue) {
        tail = tail->next;
    }
    tail->next = process;
    process->next = process_queue;
}

process_t* scheduler_next(void) {
    if(!process_queue) {
        return NULL;
    }

    if(!current_process) {
        current = process_queue;
    }
    else {
        current = current_process->next;
    }

    return current;
}



void scheduler_tick(void) {

    if(pending_destroy) {
        process_t* dead = pending_destroy;
        pending_destroy = NULL;

        address_space_destroy(&dead->address_space);
        process_free_user_pages(dead);
        pmm_free_page(dead->kernel_stack_physical);
        pmm_free_page(dead->user_stack_physical);

        kfree(dead);
    }

    if(!current_process) {
        return;
    }

    quantum_counter++;
    if(quantum_counter < SCHEDULER_QUANTUM) {
        return;
    }
    quantum_counter = 0;
    process_t* next = scheduler_next();

    if(next && next != current_process) {
        process_switch_to(next);
    }
}

process_t* scheduler_remove(process_t* process) {
    if(!process_queue || !process) {
        return NULL;
    }

    process_t* prev = process_queue;
    while(prev->next != process) {
        prev = prev->next;

        if(prev == process_queue) {
            return NULL;
        }
    }

    process_t* next = process->next;
    if(next == process) {
        process_queue = NULL;
        next = NULL;
    }
    else {
        prev->next = next;
        if(process_queue) {
            process_queue = next;
        }
    }
    process->next = NULL;
    return next;
}