#ifndef MEMORY_MAP_H
#define MEMORY_MAP_H

#include "e820.h"
#include "structs.h"

void memory_map_parse(struct boot_info* info);
uint32_t align_up(uint32_t value, uint32_t alignment);
uint32_t align_down(uint32_t value, uint32_t alignment);

#endif