#pragma once

#include <cstdint>

class GenericTimer
{
public:

    void Initialize();

    void StartPeriodic(
        uint32_t ticks);

    uint64_t GetFrequency() const;

private:

    void SetCompareValue(
        uint32_t ticks);

    void Enable();
};
