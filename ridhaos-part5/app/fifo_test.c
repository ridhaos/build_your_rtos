#include "os.h"
#include "os_sync.h"

static os_mutex_t mutex;
static os_sem_t gate;
static volatile unsigned mutex_order;
static volatile unsigned sem_order;

static void check(int ok)
{
    if (!ok) {
        printf("[FIFO] FAIL\r\n");
        for (;;) os_delay(1000);
    }
}
static void owner(void)
{
    check(os_mutex_lock(&mutex) == 0);
    os_delay(20); /* B then C enter the mutex wait queue */
    check(os_mutex_unlock(&mutex) == 0);
    os_delay(20); /* allow both to enter semaphore wait queue */
    check(mutex_order == 2U);
    check(os_sem_give(&gate) == 0);
    os_delay(5);
    check(sem_order == 1U);
    check(os_sem_give(&gate) == 0);
    os_delay(5);
    check(sem_order == 2U);
    printf("[FIFO] mutex and semaphore order PASS\r\n");
    for (;;) os_delay(1000);
}

static void b(void)
{
    check(os_mutex_lock(&mutex) == 0);
    check(++mutex_order == 1U);
    printf("[FIFO] B mutex\r\n");
    check(os_mutex_unlock(&mutex) == 0);
    check(os_sem_take(&gate) == 0);
    check(++sem_order == 1U);
    printf("[FIFO] B semaphore\r\n");
    for (;;) os_delay(1000);
}
static void c(void)
{
    check(os_mutex_lock(&mutex) == 0);
    check(++mutex_order == 2U);
    printf("[FIFO] C mutex\r\n");
    check(os_mutex_unlock(&mutex) == 0);
    os_delay(5); /* B queues first */
    check(os_sem_take(&gate) == 0);
    check(++sem_order == 2U);
    printf("[FIFO] C semaphore\r\n");
    for (;;) os_delay(1000);
}

int main(void)
{
    os_init();
    check(os_mutex_init(&mutex) == 0);
    check(os_sem_init(&gate, 0, 1) == 0);
    check(os_task_create(owner) == 0);
    check(os_task_create(b) == 0);
    check(os_task_create(c) == 0);
    os_start();
    for (;;) {}
}
