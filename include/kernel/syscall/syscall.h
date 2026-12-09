#pragma once

#ifndef SYSCALL_H
#define SYSCALL_H

#define SYS_EXIT    1

static inline void user_exit(void) {
    __asm__ volatile ("int $0x80" :: "a"(SYS_EXIT): "memory");
}



#endif