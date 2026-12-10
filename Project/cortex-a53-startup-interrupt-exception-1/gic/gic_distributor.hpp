#pragma once

#include <cstdint>

/**
 * @brief GICv2 Distributor Driver
 *
 * Phase-2 Step-2
 *
 * Programs the Distributor portion of GIC.
 */
class GicDistributor
{
public:

    explicit GicDistributor(
        uintptr_t baseAddress);

    void Initialize();

    void EnableInterrupt(
        uint32_t interruptId);

    void DisableInterrupt(
        uint32_t interruptId);

    void SetPriority(
        uint32_t interruptId,
        uint8_t priority);

    void SetTargetCpu(
        uint32_t interruptId,
        uint8_t cpuMask);

    void ConfigureLevelTriggered(
        uint32_t interruptId);

    void ConfigureEdgeTriggered(
        uint32_t interruptId);

private:

    uintptr_t m_baseAddress;

private:

    uint32_t Read32(
        uint32_t offset) const;

    void Write32(
        uint32_t offset,
        uint32_t value);
};