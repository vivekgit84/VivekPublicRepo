#include <signal.h>
#include <stdio.h>
#include <time.h>

static volatile sig_atomic_t keep_running = 1;

static void handle_signal(int signal_number)
{
    (void)signal_number;
    keep_running = 0;
}

int main(void)
{
    struct timespec delay = { .tv_sec = 10, .tv_nsec = 0 };

    signal(SIGTERM, handle_signal);
    signal(SIGINT, handle_signal);
    setvbuf(stdout, NULL, _IOLBF, 0);

    puts("hello-service: started");

    while (keep_running) {
        puts("hello-service: application is running");
        while (nanosleep(&delay, &delay) == -1 && keep_running) {
            /* Resume the remaining delay if interrupted by a signal. */
        }
        delay.tv_sec = 10;
        delay.tv_nsec = 0;
    }

    puts("hello-service: stopping");
    return 0;
}
