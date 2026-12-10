volatile uint64_t g_irqCounter = 0;

void TestInterruptHandler()
{
    ++g_irqCounter;
}