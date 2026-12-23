#include "fsl_device_registers.h"
#include "os.h"
#include "os_arch.h"

uint32_t arch_core_clock_hz(void)
{
    return SystemCoreClock;
}
void systick_init(void)
{
    const uint32_t hz = arch_core_clock_hz();
    const uint32_t clocks = hz / OS_TICK_HZ;
    SysTick->CTRL = 0U;
    if (hz % OS_TICK_HZ != 0U || clocks == 0U ||
        (clocks - 1U) > SysTick_LOAD_RELOAD_Msk) {
        os_printf("[KERNEL] invalid SysTick clock\r\n");
        for (;;) {}
    }
    SysTick->LOAD = clocks - 1U;
    SysTick->VAL = 0U;
    const uint32_t lowest = (1UL << __NVIC_PRIO_BITS) - 1U;
    NVIC_SetPriority(PendSV_IRQn, lowest);
    NVIC_SetPriority(SysTick_IRQn, lowest - 1U);
    SCB->ICSR = SCB_ICSR_PENDSTCLR_Msk | SCB_ICSR_PENDSVCLR_Msk;
}
void systick_start(void)
{
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |
                    SysTick_CTRL_TICKINT_Msk |
                    SysTick_CTRL_ENABLE_Msk;
}
void SysTick_Handler(void)
{
    if (scheduler_on_tick())
        arch_request_switch();
}
