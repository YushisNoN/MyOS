#pragma once

#ifndef SYSCALL_H
#define SYSCALL_H

#define SYS_EXIT          1
#define SYS_WRITE         2
#define SYS_READ          3
#define SYS_CLEAR         4
#define SYS_UPTIME        5
#define SYS_MODULE_LOAD   6
#define SYS_MODULE_UNLOAD 7


void syscall_wake_reader(void);
int syscall_reader_waiting(void);

#endif