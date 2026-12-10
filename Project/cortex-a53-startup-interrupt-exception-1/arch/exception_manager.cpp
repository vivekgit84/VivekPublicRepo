#include "gic/gic_driver.hpp"
#include "interrupts/interrupt_controller.hpp"

extern "C"
void ExceptionManager_HandleIrq()
{
    GicDriver gic;

    const auto interruptId =
        gic.AcknowledgeInterrupt();

    InterruptController::
        Instance().
            Dispatch(
                interruptId);

    gic.EndOfInterrupt(
        interruptId);
}