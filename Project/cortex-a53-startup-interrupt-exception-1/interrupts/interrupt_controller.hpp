#pragma once

#include <cstdint>

#include "isr.hpp"

class InterruptController
{
public:

    static constexpr uint32_t MaxInterrupts =
        256U;

public:

    static InterruptController&
    Instance();
    public:

    InterruptController();

    void RegisterHandler(
        uint32_t interruptId,
        IsrHandler handler);

    void Dispatch(
        uint32_t interruptId);

private:

    // Private member variables

private:

    IsrHandler m_handlers[
        MaxInterrupts];
};