#include "gic_cpu_interface.hpp"
#include "gic_registers.hpp"

GicCpuInterface::GicCpuInterface(
    uintptr_t baseAddress)
    : m_baseAddress(baseAddress)
{
}

uint32_t GicCpuInterface::Read32(
    uint32_t offset) const
{
    return MmioRead32(
        m_baseAddress + offset);
}

void GicCpuInterface::Write32(
    uint32_t offset,
    uint32_t value)
{
    MmioWrite32(
        m_baseAddress + offset,
        value);
}

void GicCpuInterface::Initialize()
{
    /*
     * Accept all priorities
     */
    Write32(
        Gic::GICC_PMR,
        0xFFU);

    /*
     * No preemption groups
     */
    Write32(
        Gic::GICC_BPR,
        0U);

    /*
     * Enable CPU Interface
     */
    Write32(
        Gic::GICC_CTLR,
        1U);

    DataSyncBarrier();
    InstructionSyncBarrier();
}

void GicCpuInterface::SetPriorityMask(
    uint8_t priorityMask)
{
    Write32(
        Gic::GICC_PMR,
        priorityMask);
}

uint32_t GicCpuInterface::AcknowledgeInterrupt()
{
    return Read32(
        Gic::GICC_IAR);
}

void GicCpuInterface::EndOfInterrupt(
    uint32_t interruptId)
{
    Write32(
        Gic::GICC_EOIR,
        interruptId);
}