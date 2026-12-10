#include "gic/gic_driver.hpp"

#include "gic/interrupt_ids.hpp"

#include "interrupts/interrupt_controller.hpp"

#include "application/timer_handler.hpp"

#include "timer/generic_timer.hpp"

extern "C"
int main()
{
    GicDriver gic;

    GenericTimer timer;

    gic.Initialize();

    InterruptController::
        Instance().
            RegisterHandler(
                InterruptId::
                    GenericTimerNonSecure,

                TimerHandler);

    /*
     * Example:
     * 1,000,000 timer ticks
     */

    timer.StartPeriodic(
        1000000U);

    while (true)
    {
        asm volatile(
            "wfi");
    }

    return 0;
}