.global IrqCurrentEL_SPX

.extern ExceptionManager_HandleIrq

IrqCurrentEL_SPX:

    stp x0, x1, [sp, #-16]!

    bl ExceptionManager_HandleIrq

    ldp x0, x1, [sp], #16

    eret