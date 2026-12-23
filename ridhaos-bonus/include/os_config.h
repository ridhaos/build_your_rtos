#ifndef OS_CONFIG_H
#define OS_CONFIG_H
#define OS_TICK_HZ            1000UL
#define OS_TIME_SLICE_TICKS    10UL
#define OS_MAX_TASKS           4U
#define OS_STACK_WORDS         512U
#if OS_MAX_TASKS < 3
#error "The board demo requires three application tasks"
#endif
#endif
