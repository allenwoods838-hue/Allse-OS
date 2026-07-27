# Makefile for Allse-OS
# Build system for x86 OS development on macOS (Intel)

# Tools
AS = as
LD = ld
CC = gcc
OBJCOPY = objcopy

# Flags
ASFLAGS = --32
LDFLAGS = -m elf_i386 -T linker.ld -nostdlib
CFLAGS = -m32 -ffreestanding -fno-stack-protector -fno-pic -nostdlib -nostartfiles -c -Wall -Wextra
QEMU = qemu-system-i386

# Output files
BOOTLOADER = boot.bin
KERNEL = kernel.bin
OS_IMAGE = allse-os.img

# Default target
all: $(OS_IMAGE)

# Assemble the bootloader
boot.o: boot.asm
$(AS) $(ASFLAGS) -o boot.o boot.asm

# Create binary from bootloader object
boot.bin: boot.o
$(LD) -m elf_i386 -N -e _start -Ttext 0x7C00 boot.o -o boot.elf
$(OBJCOPY) -O binary -S boot.elf boot.bin

# Compile the kernel
kernel.o: kernel.c
$(CC) $(CFLAGS) -o kernel.o kernel.c

# Link the kernel
kernel.bin: kernel.o
$(LD) $(LDFLAGS) -o kernel.elf kernel.o
$(OBJCOPY) -O binary -S kernel.elf kernel.bin

# Create bootable disk image
$(OS_IMAGE): boot.bin kernel.bin
cat boot.bin kernel.bin > $(OS_IMAGE)
@echo "OS image created: $(OS_IMAGE)"

# Run in QEMU
run: $(OS_IMAGE)
$(QEMU) -drive format=raw,file=$(OS_IMAGE)

# Debug mode with GDB
debug: $(OS_IMAGE)
$(QEMU) -s -S -drive format=raw,file=$(OS_IMAGE)

# Clean build artifacts
clean:
rm -f *.o *.bin *.elf $(OS_IMAGE)

# Install dependencies (for Homebrew on macOS)
install-deps:
@echo "Installing required tools..."
brew install nasm qemu i686-elf-binutils i686-elf-gcc
@echo "Installation complete!"

.PHONY: all run debug clean install-deps
