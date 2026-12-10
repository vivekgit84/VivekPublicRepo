.section .vectors
.align 11

.global vectors

.extern IrqCurrentEL_SPX

vectors:

    b .
    b .

    b .
    b .

    b .
    b IrqCurrentEL_SPX

    b .
    b .

    b .
    b .

    b .
    b .

    b .
    b .

    b .
    b .