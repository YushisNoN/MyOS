#include "memory_map.h"
#include "print.h"
#include "structs.h"

void memory_map_parse(struct boot_info* info) {
    struct e820_entry* entry = (struct e820_entry*)info->memory_map_address;

    for(uint32_t i = 0; i < info->memory_map_count; i++) {
        kprintf("E820 entry: %d\n", i);
        kprintf("Base: %d\n", (uint32_t)entry->base);
        kprintf("Length: %d\n", (uint32_t)entry->length);

        kprintf("Type: %d\n", entry->type);
        kprintf("Attributes: %d\n", entry->attributes);

        kprintf("\n");

        entry++;
    }
}
