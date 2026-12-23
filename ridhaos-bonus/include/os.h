#ifndef OS_H
#define OS_H
#include <stdint.h>
#include "os_config.h"

typedef enum {
    OS_READY,
    OS_DELAYED,
    OS_WAITING
} os_state_t;

typedef struct os_task {
    uint32_t *sp;
    struct os_task *next;
    volatile os_state_t state;
    volatile uint32_t remaining_ticks;
    struct os_task *wait_next;
} os_task_t;

extern volatile uint32_t os_ticks;
extern os_task_t *os_task_head;
extern os_task_t *os_current_task;
extern os_task_t *os_idle_task;

void os_init(void);
void os_start(void);
int os_task_create(void (*entry)(void));
void os_delay(uint32_t ticks);
void os_yield(void);

void task_system_init(void);
int task_create_idle(void);
void os_task_exit(void);
void scheduler_init(void);
int scheduler_on_tick(void);
uint32_t *scheduler_select_next(uint32_t *saved_sp);
void systick_init(void);
void systick_start(void);
void SysTick_Handler(void);
void uart_init(void);
int os_printf(const char *format, ...);
void start_kernel(void);
void PendSV_Handler(void);
#endif
