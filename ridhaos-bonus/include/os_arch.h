#ifndef OS_ARCH_H
#define OS_ARCH_H
#include <stdint.h>
uint32_t arch_irq_save(void);
void arch_irq_restore(uint32_t previous);
void arch_request_switch(void);
void arch_idle_wait(void);
int arch_in_exception(void);
uint32_t arch_core_clock_hz(void);
#endif
