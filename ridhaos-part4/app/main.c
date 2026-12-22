#include <stdint.h>
#include "os.h"

static void task_a(void)
{
    printf("[A] before initial yield\r\n");
    os_yield();
    printf("[A] after initial yield\r\n");
    for (;;) {
        uint32_t start = os_ticks;
        printf("[A] sleep tick=%lu\r\n", (unsigned long)start);
        os_delay(40);
        uint32_t elapsed = os_ticks - start;
        printf("[A] wake elapsed=%lu %s\r\n", (unsigned long)elapsed,
               elapsed >= 40U ? "PASS" : "FAIL");
    }
}

static void task_b(void)
{
    for (;;) {
        printf("[B] yield tick=%lu\r\n", (unsigned long)os_ticks);
        os_yield();
        printf("[B] delay tick=%lu\r\n", (unsigned long)os_ticks);
        os_delay(15);
    }
}

int main(void)
{
    os_init();
    if (os_task_create(task_a) || os_task_create(task_b)) {
        printf("[APP] task creation FAIL\r\n");
        for (;;) {}
    }
    os_start();
    for (;;) {}
}
