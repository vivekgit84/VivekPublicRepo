#include "timer_handler.hpp"

volatile unsigned long long
g_timerTicks = 0;

void TimerHandler()
{
    ++g_timerTicks;
}