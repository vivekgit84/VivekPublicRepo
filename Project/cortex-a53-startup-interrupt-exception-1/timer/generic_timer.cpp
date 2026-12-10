#include "generic_timer.hpp"

uint64_t
GenericTimer::GetFrequency() const
{
    uint64_t frequency;

    asm volatile(
        "mrs %0, CNTFRQ_EL0"
        : "=r"(frequency));

    return frequency;
}

void
GenericTimer::SetCompareValue(
    uint32_t ticks)
{
    asm volatile(
        "msr CNTP_TVAL_EL0, %0"
        :
        : "r"(ticks));
}

void
GenericTimer::Enable()
{
    /*
     * Bit[0] = Enable
     * Bit[1] = IMASK
     * Bit[2] = ISTATUS
     */

    constexpr uint32_t EnableBit = 1U;

    asm volatile(
        "msr CNTP_CTL_EL0, %0"
        :
        : "r"(EnableBit));
}

void
GenericTimer::Initialize()
{
}

void
GenericTimer::StartPeriodic(
    uint32_t ticks)
{
    SetCompareValue(
        ticks);

    Enable();
}