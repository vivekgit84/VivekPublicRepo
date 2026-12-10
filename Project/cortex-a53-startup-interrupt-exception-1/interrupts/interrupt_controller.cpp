#include "interrupt_controller.hpp"

namespace
{
    InterruptController g_controller;
}

InterruptController&
InterruptController::Instance()
{
    return g_controller;
}

InterruptController::InterruptController()
{
    for (uint32_t i = 0U;
         i < MaxInterrupts;
         ++i)
    {
        m_handlers[i] = nullptr;
    }
}

void InterruptController::RegisterHandler(
    uint32_t interruptId,
    IsrHandler handler)
{
    if (interruptId >= MaxInterrupts)
    {
        return;
    }

    m_handlers[interruptId] =
        handler;
}

void InterruptController::Dispatch(
    uint32_t interruptId)
{
    if (interruptId >= MaxInterrupts)
    {
        return;
    }

    auto handler =
        m_handlers[interruptId];

    if (handler != nullptr)
    {
        handler();
    }
}