#include <stdint.h>
#include "os.h"
#include "os_sync.h"

static os_mutex_t resource;
static os_sem_t event;
static os_sem_t probe;
static volatile uint32_t shared_value;
static volatile uint32_t inside;

static void fail(void)
{
    printf("[TEST] FAIL\r\n");
    for (;;) os_delay(1000);
}
static void check(int ok)
{
    if (!ok) fail();
}

static void producer(void)
{
    /* Exercise the independent counting semaphore before the demo. */
    check(os_sem_give(&probe) == -1); /* starts full */
    check(os_sem_take(&probe) == 0);
    check(os_sem_take(&probe) == 0);
    check(probe.count == 0U);
    check(os_sem_give(&probe) == 0);
    check(os_sem_give(&probe) == 0);
    check(os_sem_give(&probe) == -1);
    printf("[TEST] counting semaphore PASS\r\n");

    for (;;) {
        check(os_mutex_lock(&resource) == 0);
        check(os_mutex_lock(&resource) == -1); /* non-recursive */
        check(inside == 0U);
        inside = 1U;
        uint32_t before = shared_value;
        printf("[P] holding mutex tick=%lu\r\n", (unsigned long)os_ticks);
        os_delay(20); /* intentional contention for the lab */
        check(shared_value == before);
        shared_value = before + 1U;
        inside = 0U;
        printf("[P] releasing mutex tick=%lu\r\n", (unsigned long)os_ticks);
        check(os_mutex_unlock(&resource) == 0);
        check(os_sem_give(&event) == 0);
        printf("[P] event sent\r\n");
        os_delay(40);
    }
}

static void consumer(void)
{
    uint32_t last = 0;
    for (;;) {
        check(os_mutex_unlock(&resource) == -1); /* not owner */
        printf("[C] requesting mutex tick=%lu\r\n", (unsigned long)os_ticks);
        check(os_mutex_lock(&resource) == 0);
        check(inside == 0U);
        printf("[C] acquired mutex tick=%lu\r\n", (unsigned long)os_ticks);
        check(os_mutex_unlock(&resource) == 0);

        printf("[C] waiting for event\r\n");
        check(os_sem_take(&event) == 0);
        /* Read the protected shared value after receiving the event. */
        check(os_mutex_lock(&resource) == 0);
        check(inside == 0U);
        uint32_t observed = shared_value;
        check(observed == last + 1U);
        last = observed;
        check(os_mutex_unlock(&resource) == 0);
        printf("[C] event received value=%lu PASS\r\n",
               (unsigned long)observed);
        os_delay(10);
    }
}

int main(void)
{
    os_init();
    check(os_mutex_init(&resource) == 0);
    check(os_sem_init(&event, 0, 1) == 0);
    check(os_sem_init(&probe, 2, 2) == 0);
    check(os_task_create(producer) == 0);
    check(os_task_create(consumer) == 0);
    os_start();
    for (;;) {}
}
