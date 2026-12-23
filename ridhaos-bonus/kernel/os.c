#include "os.h"
#include "os_arch.h"


/*
 * Initialize the kernel.
 */

void os_init(void)
{
    uart_init();

    task_system_init();

    scheduler_init();

    systick_init();

    os_printf("\r\n");
    os_printf("[KERNEL] Initialization complete\r\n");
    os_printf("[KERNEL] CPU frequency: %lu Hz\r\n",
           (unsigned long)arch_core_clock_hz());

    os_printf("[KERNEL] Tick frequency: %lu Hz\r\n",
           (unsigned long)OS_TICK_HZ);

    os_printf("[KERNEL] Time slice: %lu ticks\r\n",
           (unsigned long)OS_TIME_SLICE_TICKS);
}


/*
 * Start the kernel.
 */

void os_start(void)
{
    if (os_task_head == 0)
    {
        os_printf("[KERNEL] ERROR: No tasks created\r\n");
        return;
    }

    if (task_create_idle() != 0)
    {
        os_printf("[KERNEL] ERROR: Could not create idle task\r\n");
        return;
    }

    os_printf("[KERNEL] Starting scheduler...\r\n");

    /*
     * This function does not return.
     *
     * It requests the first PendSV exception.
     */

    start_kernel();
}

/* Thread-mode APIs; call only with interrupts initially enabled. */
void os_yield(void)
{
    if (!arch_in_exception() && os_current_task != 0)
        arch_request_switch();
}

void os_delay(uint32_t ticks)
{
    if (arch_in_exception() || os_current_task == 0 ||
        os_current_task == os_idle_task) return;

    if (ticks == 0) {
        os_yield();
        return;
    }

    uint32_t previous = arch_irq_save();
    if (previous != 0U) {
        arch_irq_restore(previous);
        return;
    }
    os_current_task->remaining_ticks = ticks;
    os_current_task->state = OS_DELAYED;
    arch_request_switch(); /* pending until interrupts are restored */
    arch_irq_restore(previous);
}
