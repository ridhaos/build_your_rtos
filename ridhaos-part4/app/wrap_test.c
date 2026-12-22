#include "os.h"

static void wrap_test(void)
{
    uint32_t start = os_ticks;
    os_delay(10);
    uint32_t now = os_ticks;
    uint32_t elapsed = now - start;
    printf("[WRAP] start=%lu now=%lu elapsed=%lu %s\r\n",
           (unsigned long)start, (unsigned long)now,
           (unsigned long)elapsed,
           now < start && elapsed >= 10U ? "PASS" : "FAIL");
    for (;;) os_delay(1000);
}
int main(void)
{
    os_init();
    os_ticks = UINT32_MAX - 5U;
    if (os_task_create(wrap_test) != 0) {
        printf("[WRAP] FAIL\r\n");
        for (;;) {}
    }
    os_start();
    for (;;) {}
}
