#pragma once

#define ELF_MAGIC           0x464C457F
#define ELF_CLASS_32        1
#define ELF_DATA_LSB        1
#define ELF_MACHINE_386     3
#define ELF_TYPE_EXEC       2

#define ELF_PT_LOAD         1

#define ELF_PF_X            1
#define ELF_PF_W            2
#define ELF_PF_R            4

typedef struct {
    unsigned int  magic;
    unsigned char class;
    unsigned char data;
    unsigned char version;
    unsigned char os_abi;
    unsigned char abi_version;
    unsigned char padding[7];

    unsigned short type;
    unsigned short machine;
    unsigned int   version2;
    unsigned int   entry;
    unsigned int   phoff;
    unsigned int   shoff;
    unsigned int   flags;

    unsigned short ehsize;
    unsigned short phentsize;
    unsigned short phnum;
    unsigned short shentsize;
    unsigned short shnum;
    unsigned short shstrndx;
} __attribute__((packed)) elf32_header_t;

typedef struct {
    unsigned int type;
    unsigned int offset;
    unsigned int virtual_address;
    unsigned int physical_address;
    unsigned int file_size;
    unsigned int memory_size;
    unsigned int flags;
    unsigned int alignment;
} __attribute__((packed)) elf32_program_header_t;