/*
 * vectors.S - AArch64 Exception Vector Table
 */

.section .text
.global vectors

.macro HANDLE_EXCEPTION label
    .align 7        /* Entry size is 0x80, 128 bytes */
    b \label        /* Jump to handler */
.endm

.align 11           /* Vector table must be aligned to 2KB (2^11) */
vectors:
    /* Current EL with SP0 */
    HANDLE_EXCEPTION sync_invalid_handler
    HANDLE_EXCEPTION irq_invalid_handler
    HANDLE_EXCEPTION fiq_invalid_handler
    HANDLE_EXCEPTION error_invalid_handler

    /* Current EL with SPx (This is what we use generally) */
    HANDLE_EXCEPTION sync_handler
    HANDLE_EXCEPTION irq_handler
    HANDLE_EXCEPTION fiq_invalid_handler
    HANDLE_EXCEPTION error_invalid_handler

    /* Lower EL using AArch64 */
    HANDLE_EXCEPTION sync_invalid_handler
    HANDLE_EXCEPTION irq_invalid_handler
    HANDLE_EXCEPTION fiq_invalid_handler
    HANDLE_EXCEPTION error_invalid_handler

    /* Lower EL using AArch32 */
    HANDLE_EXCEPTION sync_invalid_handler
    HANDLE_EXCEPTION irq_invalid_handler
    HANDLE_EXCEPTION fiq_invalid_handler
    HANDLE_EXCEPTION error_invalid_handler

/* Basic stubs jumping to C code */
sync_handler:
    /* Save registers (simplified) and call C handler */
    stp x29, x30, [sp, #-16]!
    bl  c_exception_handler
    ldp x29, x30, [sp], #16
    eret

irq_handler:
    stp x29, x30, [sp, #-16]!
    bl  c_irq_handler
    ldp x29, x30, [sp], #16
    eret

/* Invalid handlers - Loop forever */
sync_invalid_handler:
    b .

irq_invalid_handler:
    b .

fiq_invalid_handler:
    b .

error_invalid_handler:
    b .
