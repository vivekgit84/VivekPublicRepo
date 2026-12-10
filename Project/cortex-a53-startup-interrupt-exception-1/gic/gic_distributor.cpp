#include "gic_distributor.hpp"
#include "gic_registers.hpp"

GicDistributor::GicDistributor(
    uintptr_t baseAddress)
    : m_baseAddress(baseAddress)
{
}

uint32_t GicDistributor::Read32(
    uint32_t offset) const
{
    return MmioRead32(
        m_baseAddress + offset);
}

void GicDistributor::Write32(
    uint32_t offset,
    uint32_t value)
{
    MmioWrite32(
        m_baseAddress + offset,
        value);
}

void GicDistributor::Initialize()
{
    Write32(
        Gic::GICD_CTLR,
        0x1U);

    DataSyncBarrier();
    InstructionSyncBarrier();
}

void GicDistributor::EnableInterrupt(
    uint32_t interruptId)
{
    const uint32_t registerIndex =
        interruptId / 32U;

    const uint32_t bit =
        interruptId % 32U;

    Write32(
        Gic::GICD_ISENABLER +
        (registerIndex * 4U),

        (1UL << bit));
}

void GicDistributor::DisableInterrupt(
    uint32_t interruptId)
{
    const uint32_t registerIndex =
        interruptId / 32U;

    const uint32_t bit =
        interruptId % 32U;

    Write32(
        Gic::GICD_ICENABLER +
        (registerIndex * 4U),

        (1UL << bit));
}

void GicDistributor::SetPriority(
    uint32_t interruptId,
    uint8_t priority)
{
    volatile uint8_t* priorityRegister =
        reinterpret_cast<volatile uint8_t*>(
            m_baseAddress +
            Gic::GICD_IPRIORITYR +
            interruptId);

    *priorityRegister = priority;
}

void GicDistributor::SetTargetCpu(
    uint32_t interruptId,
    uint8_t cpuMask)
{
    volatile uint8_t* targetRegister =
        reinterpret_cast<volatile uint8_t*>(
            m_baseAddress +
            Gic::GICD_ITARGETSR +
            interruptId);

    *targetRegister = cpuMask;
}

void GicDistributor::ConfigureLevelTriggered(
    uint32_t interruptId)
{
    const uint32_t registerIndex =
        interruptId / 16U;

    const uint32_t shift =
        (interruptId % 16U) * 2U;

    uint32_t value =
        Read32(
            Gic::GICD_ICFGR +
            registerIndex * 4U);

    value &= ~(0x2U << shift);

    Write32(
        Gic::GICD_ICFGR +
        registerIndex * 4U,
        value);
}

void GicDistributor::ConfigureEdgeTriggered(
    uint32_t interruptId)
{
    const uint32_t registerIndex =
        interruptId / 16U;

    const uint32_t shift =
        (interruptId % 16U) * 2U;

    uint32_t value =
        Read32(
            Gic::GICD_ICFGR +
            registerIndex * 4U);

    value |= (0x2U << shift);

    Write32(
        Gic::GICD_ICFGR +
        registerIndex * 4U,
        value);
}