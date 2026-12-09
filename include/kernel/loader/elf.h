#pragma once

#include "elf32.h"

int elf_validate(const elf32_header_t* header);
int elf_get_program_header(const void* file, unsigned int file_size, const elf32_header_t* header, unsigned int index, elf32_program_header_t* out);

int elf_validate_segment(const elf32_program_header_t* segment, unsigned int file_size);
int elf_analyze(const void* file, unsigned int file_size, elf32_header_t* header);

struct process;

int elf_load_segment(struct process* process, const void* file, const elf32_program_header_t* segment);
int elf_load_image(struct process* process, const void* file, unsigned int file_size);