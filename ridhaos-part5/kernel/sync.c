#include <stddef.h>
#include "os_sync.h"
#include "os_arch.h"

/* Internal helpers require interrupts masked. */
static void queue_push(os_wait_queue_t *queue, os_task_t *task)
{
    task->wait_next = NULL;
    if (queue->tail != NULL)
        queue->tail->wait_next = task;
    else
        queue->head = task;
    queue->tail = task;
    task->state = OS_WAITING;
}

static os_task_t *queue_pop(os_wait_queue_t *queue)
{
    os_task_t *task = queue->head;
    if (task != NULL) {
        queue->head = task->wait_next;
        if (queue->head == NULL) queue->tail = NULL;
        task->wait_next = NULL;
    }
    return task;
}

static int task_context(void)
{
    return !arch_in_exception() && os_current_task != NULL &&
           os_current_task != os_idle_task;
}

/* Return with interrupts masked only on success. */
static int enter(uint32_t *previous)
{
    if (!task_context()) return -1;
    *previous = arch_irq_save();
    if (*previous != 0U) {
        arch_irq_restore(*previous);
        return -1;
    }
    return 0;
}

int os_mutex_init(os_mutex_t *mutex)
{
    if (mutex == NULL) return -1;
    mutex->owner = NULL;
    mutex->waiters.head = NULL;
    mutex->waiters.tail = NULL;
    return 0;
}

int os_mutex_lock(os_mutex_t *mutex)
{
    uint32_t previous;
    if (mutex == NULL || enter(&previous) != 0) return -1;
    os_task_t *self = os_current_task;
    if (mutex->owner == NULL) {
        mutex->owner = self;
    } else if (mutex->owner == self) {
        arch_irq_restore(previous);
        return -1; /* non-recursive mutex */
    } else {
        queue_push(&mutex->waiters, self);
        arch_request_switch();
        /* Unlock transfers ownership before making self ready.
         * This call resumes only after that grant. */
    }
    arch_irq_restore(previous);
    return 0;
}

int os_mutex_unlock(os_mutex_t *mutex)
{
    uint32_t previous;
    if (mutex == NULL || enter(&previous) != 0) return -1;
    if (mutex->owner != os_current_task) {
        arch_irq_restore(previous);
        return -1;
    }

    /* Direct handoff: the oldest waiter owns the mutex before
     * it is runnable. No third task can steal its grant. */
    os_task_t *next = queue_pop(&mutex->waiters);
    mutex->owner = next;
    if (next != NULL) {
        next->state = OS_READY;
        arch_request_switch();
    }
    arch_irq_restore(previous);
    return 0;
}

int os_sem_init(os_sem_t *sem, uint32_t initial, uint32_t maximum)
{
    if (sem == NULL || maximum == 0U || initial > maximum) return -1;
    sem->count = initial;
    sem->maximum = maximum;
    sem->waiters.head = NULL;
    sem->waiters.tail = NULL;
    return 0;
}

int os_sem_take(os_sem_t *sem)
{
    uint32_t previous;
    if (sem == NULL || enter(&previous) != 0) return -1;
    if (sem->count != 0U) {
        sem->count--;
    } else {
        queue_push(&sem->waiters, os_current_task);
        arch_request_switch();
        /* One token is reserved for this task by give(). */
    }
    arch_irq_restore(previous);
    return 0;
}

int os_sem_give(os_sem_t *sem)
{
    uint32_t previous;
    if (sem == NULL || enter(&previous) != 0) return -1;
    os_task_t *next = queue_pop(&sem->waiters);
    if (next != NULL) {
        next->state = OS_READY;
        arch_request_switch();
    } else if (sem->count < sem->maximum) {
        sem->count++;
    } else {
        arch_irq_restore(previous);
        return -1; /* bounded semaphore overflow */
    }
    arch_irq_restore(previous);
    return 0;
}
