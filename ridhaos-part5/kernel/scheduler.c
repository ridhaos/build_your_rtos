#include <stdint.h>
#include <stddef.h>
#include "os.h"

volatile uint32_t os_ticks = 0;
os_task_t *os_current_task = NULL;
static uint32_t ticks_in_slice = 0;

void scheduler_init(void)
{
    os_ticks = 0;
    os_current_task = NULL;
    ticks_in_slice = 0;
}

/* Called from SysTick; PendSV cannot preempt this handler. */
int scheduler_on_tick(void)
{
    os_ticks++;
    int woke = 0;
    if (os_task_head != NULL) {
        os_task_t *t = os_task_head;
        do {
            if (t->state == OS_DELAYED && t->remaining_ticks != 0U) {
                if (--t->remaining_ticks == 0U) {
                    t->state = OS_READY;
                    woke = 1;
                }
            }
            t = t->next;
        } while (t != os_task_head);
    }

    if (os_current_task == NULL) return 0;
    if (woke || ++ticks_in_slice >= OS_TIME_SLICE_TICKS) return 1;
    return 0;
}

/* Called with interrupts masked by PendSV, so SysTick cannot
 * observe the scheduler while it is changing the current task. */
uint32_t *scheduler_select_next(uint32_t *saved_sp)
{
    os_task_t *start;
    if (os_current_task != NULL) {
        os_current_task->sp = saved_sp;
        start = os_current_task->next;
    } else {
        start = os_task_head;
    }

    os_task_t *next = os_idle_task;
    if (start != NULL) {
        os_task_t *t = start;
        do {
            if (t != os_idle_task && t->state == OS_READY) {
                next = t;
                break;
            }
            t = t->next;
        } while (t != start);
    }

    /* os_start always installs idle before starting PendSV. */
    os_current_task = next;
    ticks_in_slice = 0;
    return next->sp;
}
