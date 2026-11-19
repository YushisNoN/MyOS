
CC = gcc
LD = ld
ASM = nasm
QEMU = qemu-system-i386

BUILD_DIR = build

CFLAGS = -m32 \
         -ffreestanding \
         -fno-pie \
         -fno-stack-protector \
         -fno-builtin \
         -nostdlib \
         -Wall -Wextra \
         -Iinclude \
         -Iinclude/lib \
         -Iinclude/kernel \
         -Iinclude/kernel/utils \
         -Iinclude/kernel/boot \
         -Ikernel \
         -MMD -MP \
         -c

LDFLAGS = -m elf_i386 \
          -T linker/linker.ld \
          --oformat binary

BOOT_SRC = bootloader/bootloader.asm

ASM_SRC = \
    bootloader/stub.asm \
    kernel/arch/x86/interrupts/idt.asm \
    kernel/arch/x86/timer/irq0_stub.asm

C_SRC = \
    kernel/core/kernel.c \
    kernel/arch/x86/interrupts/idt.c \
    kernel/lib/print.c \
    kernel/shell/shell.c \
    kernel/arch/x86/memory/heap/heap.c \
    kernel/arch/x86/timer/pit.c \
    kernel/arch/x86/memory/pmm/memory_map.c
    

ASM_OBJ = \
    $(BUILD_DIR)/bootloader/stub.o \
    $(BUILD_DIR)/kernel/arch/x86/interrupts/idt_asm.o \
    $(BUILD_DIR)/kernel/arch/x86/timer/irq0_stub.asm.o

C_OBJ = \
    $(BUILD_DIR)/kernel/core/kernel.o \
    $(BUILD_DIR)/kernel/arch/x86/interrupts/idt.o \
    $(BUILD_DIR)/kernel/lib/print.o \
    $(BUILD_DIR)/kernel/shell/shell.o \
    $(BUILD_DIR)/kernel/arch/x86/memory/heap/heap.o \
    $(BUILD_DIR)/kernel/arch/x86/timer/pit.o \
    $(BUILD_DIR)/kernel/arch/x86/memory/pmm/memory_map.o

DEPFILES = $(C_OBJ:.o=.d)

BOOT_BIN = $(BUILD_DIR)/boot.bin
KERNEL_BIN = $(BUILD_DIR)/kernel.bin
DISK_IMG = $(BUILD_DIR)/disk.img

.PHONY: all run clean

all: $(DISK_IMG)

# Bootloader

$(BOOT_BIN): $(BOOT_SRC)
	mkdir -p $(@D)
	$(ASM) -f bin $< -o $@

# Assembly

$(BUILD_DIR)/bootloader/stub.o: bootloader/stub.asm
	mkdir -p $(@D)
	$(ASM) -f elf32 $< -o $@

$(BUILD_DIR)/kernel/arch/x86/interrupts/idt_asm.o: kernel/arch/x86/interrupts/idt.asm
	mkdir -p $(@D)
	$(ASM) -f elf32 $< -o $@

$(BUILD_DIR)/kernel/arch/x86/timer/irq0_stub.asm.o: kernel/arch/x86/timer/irq0_stub.asm
	mkdir -p $(@D)
	$(ASM) -f elf32 $< -o $@

# C source files

$(BUILD_DIR)/kernel/%.o: kernel/%.c
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $< -o $@

# Kernel

$(KERNEL_BIN): $(ASM_OBJ) $(C_OBJ) linker/linker.ld
	mkdir -p $(@D)
	$(LD) $(LDFLAGS) -o $@ $(ASM_OBJ) $(C_OBJ)

# Disk image

$(DISK_IMG): $(BOOT_BIN) $(KERNEL_BIN)
	dd if=/dev/zero of=$@ bs=512 count=5
	dd if=$(BOOT_BIN) of=$@ bs=512 count=1 conv=notrunc
	dd if=$(KERNEL_BIN) of=$@ bs=512 seek=1 conv=notrunc

# Run

run: $(DISK_IMG)
	$(QEMU) -drive format=raw,file=$(DISK_IMG)

# Clean

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPFILES)
