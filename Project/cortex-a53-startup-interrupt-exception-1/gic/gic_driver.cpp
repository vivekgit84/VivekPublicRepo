#include "gic_driver.hpp"
#include "gic_registers.hpp"

GicDriver::GicDriver()
    :
    m_distributor(
        Gic::DistributorBase),

    m_cpuInterface(
        Gic::CpuInterfaceBase)
{
}

void GicDriver::Initialize()
{
    m_distributor.Initialize();

    m_cpuInterface.Initialize();
}

void GicDriver::EnableInterrupt(
    uint32_t interruptId)
{
    m_distributor.EnableInterrupt(
        interruptId);
}

void GicDriver::DisableInterrupt(
    uint32_t interruptId)
{
    m_distributor.DisableInterrupt(
        interruptId);
}

void GicDriver::SetPriority(
    uint32_t interruptId,
    uint8_t priority)
{
    m_distributor.SetPriority(
        interruptId,
        priority);
}

uint32_t GicDriver::AcknowledgeInterrupt()
{
    return m_cpuInterface
        .AcknowledgeInterrupt();
}

void GicDriver::EndOfInterrupt(
    uint32_t interruptId)
{
    m_cpuInterface
        .EndOfInterrupt(
            interruptId);
}