#include "memory/address_space.h"
#include "memory/paging.h"
#include "memory/pmm.h"

int address_space_create(address_space_t* address_space) {

    if(!address_space) {
        return -1;
    }

    unsigned int page_directory_physical = pmm_alloc_page();
    if(!page_directory_physical) {
        return -1;
    }

    unsigned int* new_page_directory = (unsigned int*)paging_map_temporary(page_directory_physical);
    
    if(!new_page_directory) {
        pmm_free_page(page_directory_physical);
        return -1;
    }
    
    for(unsigned int i = 0; i < 1024; i++) {
        new_page_directory[i] = 0;
    }

    unsigned int* current_page_directory = (unsigned int*)PAGE_DIRECTORY;
    for(unsigned int i = 768; i < 1023; i++) {
        new_page_directory[i] = current_page_directory[i];
    }

    new_page_directory[1023] = page_directory_physical | PAGE_PRESENT | PAGE_WRITABLE;
    paging_unmap_temporary();
    address_space->page_directory_physical = page_directory_physical;
    return 0;
}

void address_space_switch(address_space_t* address_space) {
    if(!address_space) {
        return;
    }
    paging_switch_directory(address_space->page_directory_physical);
}