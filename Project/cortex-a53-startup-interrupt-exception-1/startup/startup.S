.section .text.boot

.global _start

.extern main
.extern vectors
.extern __stack_top

_start:

    ldr x0, =__stack_top
    mov sp, x0

    ldr x0, =vectors
    msr VBAR_EL1, x0

    isb

    bl main

1:
    wfe
    b 1b