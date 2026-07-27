# Bootloader Assembly Code
# This is the boot sector code that loads the kernel

.section .text
.global _start

.code16gcc

_start:
    # Disable interrupts
    cli
    
    # Clear direction flag
    cld
    
    # Set up stack
    movw $0x9000, %ax
    movw %ax, %ss
    movw $0xfff0, %sp
    
    # Print boot message
    movw $boot_message, %si
    call print_string
    
    # Load kernel from disk
    # We'll load sectors 2-10 (kernel starts at sector 2)
    movb $10, %al          # Number of sectors to read
    movb $2, %cl           # Starting sector (sector 2)
    movw $0x1000, %bx      # Load address (0x1000:0x0000 = physical 0x10000)
    call disk_read
    
    # Jump to kernel
    jmp 0x9000:0x0000

# Print string function
# Input: SI points to null-terminated string
print_string:
    pusha
    movb $0x0e, %ah        # BIOS teletype function
.print_loop:
    lodsb                  # Load byte from SI into AL
    testb %al, %al         # Check if null terminator
    jz .print_done
    int $0x10              # BIOS video interrupt
    jmp .print_loop
.print_done:
    popa
    ret

# Disk read function
# Input: AL = number of sectors, CL = starting sector, BX = buffer address
disk_read:
    pusha
    pushw %dx
    
    # Calculate CHS values
    # For simplicity, assume 360KB floppy: 40 cylinders, 2 heads, 9 sectors/track
    pushw %ax
    pushw %bx
    movb $9, %bl           # Sectors per track
    divb %bl               # AL = quotient, AH = remainder
    incb %ah               # Sector number (1-indexed)
    movb %ah, %cl          # Store in CL
    popw %bx
    popw %ax
    
    movb $0, %ch           # Cylinder high bits
    movb $0, %dh           # Head number
    
    popw %dx
    
    # Set up for INT 0x13
    movb $2, %ah           # Read sectors function
    movb $1, %dl           # Drive 0
    int $0x13              # BIOS disk interrupt
    
    jc disk_error
    popa
    ret

disk_error:
    movw $error_message, %si
    call print_string
    jmp .

# Data section
.section .rodata
boot_message:
    .string "Allse-OS Booting...\r\n"
    
error_message:
    .string "Disk Error!\r\n"

# Pad to 510 bytes and add boot signature
.org 510
.word 0xaa55
