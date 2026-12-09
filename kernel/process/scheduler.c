#include "kernel/process/scheduler.h"
#include "structs.h"
#define SCHEDULER_QUANTUM   5


static process_t* process_queue = NULL;
static process_t* current = NULL;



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

extern process_t* current_process;
static unsigned int quantum_counter = 0;
void process_switch_to(process_t* process);

void scheduler_tick(void) {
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