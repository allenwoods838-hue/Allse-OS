/* Linker script for Allse-OS kernel */

ENTRY(kernel_main)

SECTIONS
{
    /* Load the kernel at 1MB (typical location after bootloader) */
    . = 0x100000;

    /* Code section */
    .text : ALIGN(4K)
    {
        *(.text*)
    }

    /* Read-only data section */
    .rodata : ALIGN(4K)
    {
        *(.rodata*)
    }

    /* Data section */
    .data : ALIGN(4K)
    {
        *(.data*)
    }

    /* BSS section (uninitialized data) */
    .bss : ALIGN(4K)
    {
        *(COMMON)
        *(.bss*)
    }
}
