#include <stdint.h>
#include <stddef.h>

#include "os.h"
#include "os_arch.h"

/*
 * Task Control Blocks.
 */

/* One extra slot is reserved for the idle task. */
static os_task_t os_tasks[OS_MAX_TASKS + 1U];
os_task_t *os_idle_task = NULL;

/*
 * Each task has its own stack.
 *
 * The stacks are aligned to 8 bytes, as required
 * by the Cortex-M exception and ABI alignment rules.
 */

static uint32_t task_stacks[OS_MAX_TASKS + 1U][OS_STACK_WORDS]
    __attribute__((aligned(8)));

os_task_t *os_task_head = NULL;

static uint32_t task_count = 0;


/*
 * Called if a task function returns.
 */

void os_task_exit(void)
{
    os_printf("[KERNEL] ERROR: A task returned!\r\n");

    while (1)
    {
        /*
         * A task must not return in this implementation.
         */
    }
}


/*
 * Initialize task management.
 */

void task_system_init(void)
{
    os_task_head = NULL;
    os_idle_task = NULL;
    task_count = 0;
}


/*
 * Create the initial stack frame for a task.
 *
 * The stack must look as if the task had already
 * been interrupted by the processor.
 */

static uint32_t *task_stack_init(void (*entry)(void),
                                uint32_t *stack_top)
{
    uint32_t *sp = stack_top;

    /*
     * Reserve space for:
     *
     * R4-R11: 8 software-saved registers
     *
     * R0-R3, R12, LR, PC, xPSR:
     * 8 hardware-stacked registers
     */

    sp -= 16;

    /*
     * Software-saved registers.
     *
     * R4-R11.
     */

    for (uint32_t i = 0; i < 8; i++)
    {
        sp[i] = 0;
    }

    /*
     * Hardware exception frame.
     */

    sp[8]  = 0;                         /* R0    */
    sp[9]  = 0;                         /* R1    */
    sp[10] = 0;                         /* R2    */
    sp[11] = 0;                         /* R3    */
    sp[12] = 0;                         /* R12   */

    sp[13] = (uint32_t)os_task_exit;    /* LR    */

    /*
     * The stacked PC must be halfword aligned.
     * The Thumb state is indicated by xPSR.T.
     */

    sp[14] = ((uint32_t)entry) & ~1UL;  /* PC    */

    sp[15] = 0x01000000UL;              /* xPSR  */

    return sp;
}


/*
 * Add a task to the circular task list.
 */

static int task_add(void (*entry)(void), uint32_t capacity)
{
    if (entry == NULL)
    {
        return -1;
    }

    if (task_count >= capacity)
    {
        return -1;
    }

    os_task_t *task = &os_tasks[task_count];

    uint32_t *stack_top =
        &task_stacks[task_count][OS_STACK_WORDS];

    task->sp = task_stack_init(entry, stack_top);
    task->state = OS_READY;
    task->remaining_ticks = 0;
    task->wait_next = NULL;

    /*
     * First task:
     * The task points to itself.
     */

    if (os_task_head == NULL)
    {
        os_task_head = task;
        task->next = task;
    }
    else
    {
        /*
         * Find the last task in the circular list.
         */

        os_task_t *tail = os_task_head;

        while (tail->next != os_task_head)
        {
            tail = tail->next;
        }

        tail->next = task;
        task->next = os_task_head;
    }

    task_count++;

    return 0;
}

/* Create application tasks only before the scheduler starts. */
int os_task_create(void (*entry)(void))
{
    if (os_current_task != NULL || os_idle_task != NULL)
        return -1;

    return task_add(entry, OS_MAX_TASKS);
}

static void idle_entry(void)
{
    for (;;) arch_idle_wait();
}

int task_create_idle(void)
{
    if (os_idle_task != NULL) return 0;
    if (task_add(idle_entry, OS_MAX_TASKS + 1U) != 0) return -1;
    os_idle_task = &os_tasks[task_count - 1U];
    return 0;
}
