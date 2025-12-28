/*
 * start.S - Assembly entry point
 */

.section ".text.boot"

.global _start

_start:
    /* Get the processor ID */
    mrs     x0, mpidr_el1
    and     x0, x0, #0xFF        // Check processor id
    cbz     x0, master           // Hang for all non-primary CPU

hang:
    wfe
    b       hang

master:
    /* Setup Stack Pointer */
    /* Stack grows down from just below the kernel load address or a definition */
    /* Let's set it to 0x40000000 + some offset, but actually .bss end is safer. */
    /* Or just 0x48000000 */
    ldr     x0, =_start
    mov     sp, x0

    /* Clear BSS (optional for minimal OS but good practice) */
    ldr     x0, =__bss_start
    ldr     x1, =__bss_end
    
clear_bss:
    cmp     x0, x1
    b.eq    run_kernel
    str     xzr, [x0], #8
    b       clear_bss

    /* Setup Vector Table */
set_vectors:
    ldr     x0, =vectors
    msr     vbar_el1, x0

run_kernel:
    /* Jump to C code */
    bl      kernel_main

    /* If we return, hang */
    b       hang
