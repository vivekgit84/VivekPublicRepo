#pragma once

#include <cstdint>

#include "gic_distributor.hpp"
#include "gic_cpu_interface.hpp"

class GicDriver
{
public:

    GicDriver();

    void Initialize();

    void EnableInterrupt(
        uint32_t interruptId);

    void DisableInterrupt(
        uint32_t interruptId);

    void SetPriority(
        uint32_t interruptId,
        uint8_t priority);

    uint32_t AcknowledgeInterrupt();

    void EndOfInterrupt(
        uint32_t interruptId);

private:

    GicDistributor m_distributor;

    GicCpuInterface m_cpuInterface;
};