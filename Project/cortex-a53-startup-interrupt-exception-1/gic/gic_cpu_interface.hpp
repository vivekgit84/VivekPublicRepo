#pragma once

#include <cstdint>

/**
 * @brief GICv2 CPU Interface Driver
 *
 * Handles:
 *  - Interrupt acknowledge
 *  - End Of Interrupt
 *  - Priority masking
 */
class GicCpuInterface
{
public:

    explicit GicCpuInterface(
        uintptr_t baseAddress);

    void Initialize();

    void SetPriorityMask(
        uint8_t priorityMask);

    uint32_t AcknowledgeInterrupt();

    void EndOfInterrupt(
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