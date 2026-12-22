#ifndef OS_SYNC_H
#define OS_SYNC_H
#include "os.h"

typedef struct {
    os_task_t *head;
    os_task_t *tail;
} os_wait_queue_t;

typedef struct {
    os_task_t *owner;
    os_wait_queue_t waiters;
} os_mutex_t;

typedef struct {
    uint32_t count;
    uint32_t maximum;
    os_wait_queue_t waiters;
} os_sem_t;

/* Init before first use; never reinitialize a live object.
 * All take/give/lock/unlock calls: task context, interrupts enabled.
 * Returns 0 on success, -1 for invalid use/overflow.
 * A contended call waits indefinitely until directly granted. */
int os_mutex_init(os_mutex_t *mutex);
int os_mutex_lock(os_mutex_t *mutex);
int os_mutex_unlock(os_mutex_t *mutex);
int os_sem_init(os_sem_t *sem, uint32_t initial, uint32_t maximum);
int os_sem_take(os_sem_t *sem);
int os_sem_give(os_sem_t *sem);
#endif
