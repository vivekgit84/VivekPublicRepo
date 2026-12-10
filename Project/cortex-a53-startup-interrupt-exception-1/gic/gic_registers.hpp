#pragma once

/**
 * @file gic_registers.hpp
 *
 * @brief ARM GICv2 Register Definitions
 *
 * Cortex-A53 Learning Project
 *
 * Phase-2 Step-1:
 * Register Layer Only
 */

#include <cstdint>

namespace Gic
{
    /*
     * ============================================================
     * Base Addresses
     * ============================================================
     *
     * These addresses are platform-specific.
     *
     * Current values are educational placeholders.
     *
     * Examples:
     *
     * QEMU Virt:
     *     Distributor  = 0x08000000
     *     CPU Interface= 0x08010000
     */

    constexpr uintptr_t DistributorBase =
        0x08000000U;

    constexpr uintptr_t CpuInterfaceBase =
        0x08010000U;

    /*
     * ============================================================
     * Distributor Registers
     * ============================================================
     */

    constexpr uint32_t GICD_CTLR       = 0x000;
    constexpr uint32_t GICD_TYPER      = 0x004;
    constexpr uint32_t GICD_IIDR       = 0x008;

    constexpr uint32_t GICD_IGROUPR    = 0x080;

    constexpr uint32_t GICD_ISENABLER  = 0x100;
    constexpr uint32_t GICD_ICENABLER  = 0x180;

    constexpr uint32_t GICD_ISPENDR    = 0x200;
    constexpr uint32_t GICD_ICPENDR    = 0x280;

    constexpr uint32_t GICD_IPRIORITYR = 0x400;

    constexpr uint32_t GICD_ITARGETSR  = 0x800;

    constexpr uint32_t GICD_ICFGR      = 0xC00;

    /*
     * ============================================================
     * CPU Interface Registers
     * ============================================================
     */

    constexpr uint32_t GICC_CTLR = 0x0000;

    constexpr uint32_t GICC_PMR  = 0x0004;

    constexpr uint32_t GICC_BPR  = 0x0008;

    constexpr uint32_t GICC_IAR  = 0x000C;

    constexpr uint32_t GICC_EOIR = 0x0010;

    constexpr uint32_t GICC_RPR  = 0x0014;

    constexpr uint32_t GICC_HPPIR = 0x0018;
}

/**
 * ================================================================
 * MMIO Helpers
 * ================================================================
 */

inline uint32_t MmioRead32(
    uintptr_t address)
{
    return *reinterpret_cast<
        volatile uint32_t*>(
            address);
}

inline void MmioWrite32(
    uintptr_t address,
    uint32_t value)
{
    *reinterpret_cast<
        volatile uint32_t*>(
            address)
        = value;
}

/**
 * ================================================================
 * Barrier Helpers
 * ================================================================
 */

inline void DataSyncBarrier()
{
    asm volatile("dsb sy");
}

inline void InstructionSyncBarrier()
{
    asm volatile("isb");
}