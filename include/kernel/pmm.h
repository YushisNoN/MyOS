#pragma once

#define PAGE_SIZE   4
#define PAGE_SHIFT  1

void pmm_init();
void pmm_alloc_page();
void pmm_free_page();