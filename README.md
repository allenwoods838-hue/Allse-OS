# Allse-OS

A minimal x86 operating system written in Assembly and C, designed to boot on Intel CPUs. This project demonstrates the fundamentals of OS development including bootloader creation, kernel development, and VGA text mode output.

## Project Structure

```
Allse-OS/
├── boot.asm          # Bootloader assembly code (first 512 bytes)
├── kernel.c          # Kernel written in C
├── linker.ld         # Linker script for kernel
├── Makefile          # Build automation
└── README.md         # This file
```

## Prerequisites

### macOS (Intel CPU)

You'll need the following tools installed:

1. **Xcode Command Line Tools**
   ```bash
   xcode-select --install
   ```

2. **Homebrew** (if not already installed)
   ```bash
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
   ```

3. **Required Packages**
   ```bash
   brew install qemu nasm binutils gcc
   ```

   Or use the Makefile target:
   ```bash
   make install-deps
   ```

**Note:** For cross-compilation, you may want to build a cross-compiler toolchain (i686-elf-gcc). See the "Building a Cross-Compiler" section below.

## Building the OS

### Quick Build

```bash
make all
```

This will create `allse-os.img`, a bootable disk image.

### Individual Steps

1. **Assemble the bootloader:**
   ```bash
   make boot.bin
   ```

2. **Compile the kernel:**
   ```bash
   make kernel.bin
   ```

3. **Create disk image:**
   ```bash
   make allse-os.img
   ```

### Clean Build Artifacts

```bash
make clean
```

## Running the OS

### Using QEMU (Recommended)

```bash
make run
```

This launches the OS in QEMU emulator.

### Debug Mode

To debug with GDB:

```bash
make debug
```

Then in another terminal:
```bash
gdb
(gdb) target remote localhost:1234
(gdb) continue
```

### Manual QEMU Commands

```bash
qemu-system-i386 -drive format=raw,file=allse-os.img
```

With debugging:
```bash
qemu-system-i386 -s -S -drive format=raw,file=allse-os.img
```

## How It Works

### Bootloader (boot.asm)

The bootloader is a 512-byte program that:
1. Sets up the stack segment
2. Prints a boot message using BIOS interrupts
3. Loads the kernel from disk sectors 2-10 into memory
4. Jumps to the kernel entry point

Key features:
- Uses BIOS interrupt 0x10 for video output
- Uses BIOS interrupt 0x13 for disk reading
- Ends with boot signature `0xAA55`

### Kernel (kernel.c)

The kernel provides:
- VGA text mode output (80x25 characters)
- Color support (16 colors)
- Basic string and integer printing
- Screen scrolling

Memory layout:
- Bootloader: `0x7C00`
- Kernel: `0x100000` (1MB)
- VGA Buffer: `0xB8000`

## Building a Cross-Compiler (Optional but Recommended)

For production OS development, build a dedicated cross-compiler:

```bash
# Install dependencies
brew install gmp mpfr libmpc isl

# Download and build binutils
export PREFIX="$HOME/opt/cross"
export TARGET=i686-elf
export PATH="$PREFIX/bin:$PATH"

mkdir ~/src && cd ~/src
curl -O https://ftp.gnu.org/gnu/binutils/binutils-2.40.tar.xz
tar xf binutils-2.40.tar.xz
cd binutils-2.40
mkdir build && cd build
../configure --target=$TARGET --prefix="$PREFIX" --with-sysroot --disable-nls --disable-werror
make && make install

# Download and build GCC
cd ~/src
curl -O https://ftp.gnu.org/gnu/gcc/gcc-13.2.0/gcc-13.2.0.tar.xz
tar xf gcc-13.2.0.tar.xz
cd gcc-13.2.0
mkdir build && cd build
../configure --target=$TARGET --prefix="$PREFIX" --disable-nls --enable-languages=c,c++ --without-headers
make all-gcc all-target-libgcc
make install-gcc install-target-libgcc
```

Then update the Makefile to use the cross-compiler:
```makefile
CC = i686-elf-gcc
LD = i686-elf-ld
AS = i686-elf-as
OBJCOPY = i686-elf-objcopy
```

## Troubleshooting

### Common Issues

1. **"Illegal instruction" or architecture errors:**
   - Ensure you're using `-m32` flag for 32-bit compilation
   - Install 32-bit libraries: `brew install gcc --with-multilib`

2. **Boot fails in QEMU:**
   - Verify boot.bin is exactly 512 bytes with proper signature
   - Check that kernel.bin is properly linked at 0x100000

3. **No output on screen:**
   - Ensure VGA memory address is correct (0xB8000)
   - Check that kernel_main is being called

### Useful Commands

Check bootloader size:
```bash
ls -l boot.bin  # Should be 512 bytes
```

Examine binary:
```bash
hexdump -C boot.bin
objdump -D -m i386 -b binary boot.bin
```

## Resources

- [OSDev Wiki](https://wiki.osdev.org/)
- [Bran's Kernel Development Tutorial](https://github.com/brandonwilkerson/os-dev)
- [Writing an OS in Rust](https://os.phil-opp.com/)
- [Intel® 64 and IA-32 Architectures Software Developer Manuals](https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html)

## License

This project is open source and available for educational purposes.

## Contributing

Feel free to submit issues and enhancement requests!