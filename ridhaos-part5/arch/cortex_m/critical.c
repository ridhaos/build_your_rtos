#include "os_arch.h"

#define SCB_ICSR (*(volatile uint32_t *)0xE000ED04UL)

uint32_t arch_irq_save(void)
{
    uint32_t previous;
    __asm volatile ("mrs %0, primask\n cpsid i" : "=r"(previous) :: "memory");
    return previous;
}

void arch_irq_restore(uint32_t previous)
{
    __asm volatile ("msr primask, %0\n isb" :: "r"(previous) : "memory");
}

void arch_request_switch(void)
{
    SCB_ICSR = 1UL << 28;
    __asm volatile ("dsb\n isb" ::: "memory");
}

void arch_idle_wait(void)
{
    __asm volatile ("wfi" ::: "memory");
}

int arch_in_exception(void)
{
    uint32_t ipsr;
    __asm volatile ("mrs %0, ipsr" : "=r"(ipsr));
    return ipsr != 0;
}
