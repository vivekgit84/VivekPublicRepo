#pragma once

#include <cstdint>

/**
 * ARM GIC Interrupt IDs
 *
 * Cortex-A53 Learning Project
 */

namespace InterruptId
{
    /*
     * ============================
     * SGI
     * ============================
     */

    constexpr uint32_t Sgi0  = 0;
    constexpr uint32_t Sgi1  = 1;
    constexpr uint32_t Sgi2  = 2;
    constexpr uint32_t Sgi3  = 3;
    constexpr uint32_t Sgi4  = 4;
    constexpr uint32_t Sgi5  = 5;
    constexpr uint32_t Sgi6  = 6;
    constexpr uint32_t Sgi7  = 7;
    constexpr uint32_t Sgi8  = 8;
    constexpr uint32_t Sgi9  = 9;
    constexpr uint32_t Sgi10 = 10;
    constexpr uint32_t Sgi11 = 11;
    constexpr uint32_t Sgi12 = 12;
    constexpr uint32_t Sgi13 = 13;
    constexpr uint32_t Sgi14 = 14;
    constexpr uint32_t Sgi15 = 15;

    /*
     * ============================
     * PPI
     * ============================
     */

    constexpr uint32_t GenericTimerSecure       = 29;

    constexpr uint32_t GenericTimerNonSecure    = 30;

    constexpr uint32_t GenericTimerVirtual      = 27;

    constexpr uint32_t GenericTimerHypervisor   = 26;

    /*
     * Example board interrupts
     */

    constexpr uint32_t Uart0 = 33;

    constexpr uint32_t Uart1 = 34;

    constexpr uint32_t Watchdog = 35;
}