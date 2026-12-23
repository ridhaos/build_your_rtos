.syntax unified
.cpu cortex-m33
.thumb

.global start_kernel
.global PendSV_Handler
.extern scheduler_select_next
.extern systick_start

/* All tasks and exceptions stay in one privileged security state.
 * This port uses basic, non-floating-point exception frames. */
.type start_kernel, %function
.thumb_func
start_kernel:
    cpsid i
    movs r0, #0
    msr psp, r0
    msr psplim, r0          /* no per-task limit in this teaching port */
    ldr r0, =0xE000ED04
    ldr r1, =0x10000000
    str r1, [r0]            /* PendSVSET */
    dsb
    isb
    cpsie i
1:  b 1b

.type PendSV_Handler, %function
.thumb_func
PendSV_Handler:
    cpsid i
    /* Unsupported frame or return to Handler mode: stop visibly
     * without running an invalid stack frame. */
    tst lr, #0x10
    beq context_error
    tst lr, #0x08
    beq context_error

    mrs r0, psp
    cbz r0, first_launch
    stmdb r0!, {r4-r11}
    b choose

first_launch:
    /* SDK MSP, MSPLIM, and stack symbols remain untouched.
     * The one-time boot frame on MSP is deliberately left there. */
    push {r3, lr}
    bl systick_start
    pop {r3, lr}
    movs r0, #0

choose:
    push {r3, lr}
    bl scheduler_select_next
    mov r1, r0
    pop {r3, lr}
    ldmia r1!, {r4-r11}
    msr psp, r1

    /* Retain Armv8-M security/frame/return bits from the CPU.
     * Set SPSEL to PSP; the incoming context is a basic Thread frame. */
    orr lr, lr, #4
    cpsie i
    bx lr

context_error:
    b context_error
.size PendSV_Handler, . - PendSV_Handler
