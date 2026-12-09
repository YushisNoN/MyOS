#pragma once

#ifndef SYSCALL_H
#define SYSCALL_H

#define SYS_EXIT    1
#define SYS_WRITE   2
#define SYS_READ    3


void syscall_wake_reader(void);
int syscall_reader_waiting(void);

#endif