CC = gcc
LD = ld
ASM = nasm

CFLAGS = -m32 -ffreestanding -fno-pie -fno-stack-protector \
         -fno-builtin -fno-asynchronous-unwind-tables \
         -fno-unwind-tables -nostdlib -c
LDFLAGS = -m elf_i386 -T linker.ld --oformat binary

all: disk.img

boot.bin: bootloader/bootloader.asm
	$(ASM) -f bin bootloader/bootloader.asm -o boot.bin

stub.o: stub.asm
	$(ASM) -f elf32 stub.asm -o stub.o

kernel.o: kernel/kernel.c
	$(CC) $(CFLAGS) kernel/kernel.c -o kernel.o

kernel.elf: stub.o kernel.o linker.ld
	$(LD) -m elf_i386 -T linker.ld -o kernel.elf stub.o kernel.o

kernel.bin: kernel.elf
	objcopy -O binary kernel.elf kernel.bin

disk.img: boot.bin kernel.bin
	dd if=/dev/zero of=disk.img bs=512 count=3
	dd if=boot.bin of=disk.img bs=512 count=1 conv=notrunc
	dd if=kernel.bin of=disk.img bs=512 seek=1 conv=notrunc

run: disk.img
	qemu-system-i386 -drive format=raw,file=disk.img

clean:
	rm -f *.o *.bin *.elf disk.img