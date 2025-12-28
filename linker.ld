ENTRY(_start)

SECTIONS
{
    /* QEMU virt machine loads kernel at 0x40000000 */
    . = 0x40000000;

    .text : { 
        KEEP(*(.text.boot))
        *(.text) 
    }

    .rodata : { *(.rodata) }
    
    .data : { *(.data) }

    .bss : {
        . = ALIGN(16);
        __bss_start = .;
        *(.bss) 
        *(COMMON)
        __bss_end = .;
    }
    _end = .;
}
