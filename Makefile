CC = gcc
LD = ld
ASM = nasm

CFLAGS = -m32 -ffreestanding -fno-pie -fno-stack-protector -fno-builtin -nostdlib -c
LDFLAGS = -m elf_i386 -T linker.ld --oformat binary

all: disk.img

boot.bin: bootloader/bootloader.asm
	$(ASM) -f bin bootloader/bootloader.asm -o boot.bin

stub.o: stub.asm
	$(ASM) -f elf32 stub.asm -o stub.o

idt_asm.o: kernel/idt.asm
	$(ASM) -f elf32 kernel/idt.asm -o idt_asm.o

kernel.o: kernel/kernel.c
	$(CC) $(CFLAGS) kernel/kernel.c -o kernel.o

idt.o: kernel/idt.c
	$(CC) $(CFLAGS) kernel/idt.c -o idt.o

print.o: kernel/print.c
	$(CC) $(CFLAGS) kernel/print.c -o print.o

shell.o: kernel/shell.c
	$(CC) $(CFLAGS) kernel/shell.c -o shell.o


kernel.bin: stub.o idt_asm.o kernel.o idt.o print.o shell.o linker.ld
	$(LD) $(LDFLAGS) -o kernel.bin stub.o idt_asm.o kernel.o idt.o print.o shell.o

disk.img: boot.bin kernel.bin
	dd if=/dev/zero of=disk.img bs=512 count=5
	dd if=boot.bin of=disk.img bs=512 count=1 conv=notrunc
	dd if=kernel.bin of=disk.img bs=512 seek=1 conv=notrunc

run: disk.img
	qemu-system-i386 -drive format=raw,file=disk.img

clean:
	rm -f *.o *.bin disk.img