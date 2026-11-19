#pragma once


#ifndef E820_H
#define E820_H

#include "limits.h"
#include "structs.h"

#define E820_MEMORY_USABLE 1
#define E820_MEMORY_RESERVED 2

struct e820_entry {
    uint64_t base;
    uint64_t length;
    uint32_t type;
    uint32_t attributes;
};

struct boot_info {
    uint32_t memory_map_address;
    uint32_t memory_map_count;
};

extern struct boot_info boot_info;

void memory_map_parse(struct boot_info* info);

#endif