CC = x86_64-elf-gcc
LD = x86_64-elf-ld
AS = nasm
CFLAGS = -ffreestanding -O2 -nostdlib -nostdinc -fno-builtin -fno-stack-protector
LDFLAGS = -T linker.ld -nostdlib

all: kernel.bin

boot.o: boot.s
	$(AS) -f elf64 boot.s -o boot.o

kernel.o: kernel.c
	$(CC) $(CFLAGS) -c kernel.c -o kernel.o

kernel.bin: boot.o kernel.o linker.ld
	$(LD) $(LDFLAGS) boot.o kernel.o -o kernel.bin

iso: kernel.bin
	mkdir -p iso/boot
	cp kernel.bin iso/boot/kernel.bin
	grub-mkrescue -o kernel.iso iso

run: iso
	qemu-system-x86_64 -serial stdio -cdrom kernel.iso

clean:
	rm -rf *.o *.bin iso kernel.iso
