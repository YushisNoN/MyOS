#include "memory/paging.h"
#include "print.h"

void paging_init(void) {
    unsigned int* page_directory = (unsigned int*)PAGE_DIRECTORY;

    if(page_directory[1023] & PAGE_PRESENT) {
        kprintf("[PAGING] Recursive mapping OK\n");
    } else {
        kprintf("[PAGING] Recursive mapping FAILED\n");
    }
    
}