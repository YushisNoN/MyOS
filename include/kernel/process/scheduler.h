#pragma once
#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"

void scheduler_init(void);
void scheduler_add(process_t *process);
process_t* scheduler_next(void);
void scheduler_tick(void);
process_t* scheduler_remove(process_t* process);

#endif