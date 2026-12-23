# Build Your Own RTOS 🚀

**A hands-on journey into building a Real-Time Operating System from scratch on ARM Cortex-M.**

This repository documents the development of a small RTOS, starting from a simple bare-metal application and gradually introducing the fundamental concepts behind real-time operating systems.

The goal is not just to use an RTOS, but to understand how one works internally: how tasks are created, how the processor switches between them, how scheduling decisions are made, and how tasks communicate and synchronize.

We'll build everything step by step, using C wherever possible and ARM assembly only when direct processor control is required.

No commercial RTOS, no hidden implementation, and no physical development board required. We'll use QEMU to run and experiment with our kernel.

For more information of it was implement you need to visit here : [My Website](https://ridhaos.com/).
---

## 🎯 Project goals

By the end of this series, we aim to build a small but functional RTOS with:

- Preemptive multitasking.
- Round-robin task scheduling.
- Cortex-M context switching using PendSV.
- Independent task stacks and Task Control Blocks (TCBs).
- System tick and time management.
- Task delays and voluntary yielding.
- Mutexes and semaphores.
- Basic task synchronization.
- A modular kernel architecture.
- UART-based debugging and diagnostics.

We'll also explore processor-level concepts such as exception handling, stack management, interrupt priorities, and the ARM Cortex-M execution model.

## 🧭 Learning roadmap

The project is organized into independent parts. Each part introduces a new concept, explains the underlying architecture, and provides a complete implementation that can be built and executed.

| Part | Title | Main concepts |
|---|---|---|
| 1 | **First Step on the Moon** | Bare-metal limitations, RTOS fundamentals, scheduling algorithms |
| 2 | **From First Step to First Heartbeat** | SysTick, Cortex-M exception handling, task stacks, first context switch |
| 3 | **Mission Control Takes Over: Meet PendSV** | PendSV, deferred context switching, scheduler separation, modular kernel |
| 4 | **Learning to Wait: Not Every Astronaut Is Always Moving** | Task delays, periodic tasks, voluntary yielding |
| 5 | **Working Together in Space: Mutexes and Semaphores** | Synchronization, mutual exclusion, shared resources |

Further topics may include task priorities, privileged and unprivileged execution, SVC, memory protection, and Cortex-M security features.

## 📚 Articles and source code

Each part has its own directory containing the implementation developed in that article.

### Part 1: First Step on the Moon

Introduction to the RTOS world.

Topics:
- What is an RTOS?
- Why bare-metal applications become difficult to maintain.
- Tasks and scheduling.
- Round-robin scheduling.
- Rate Monotonic Scheduling (RMS).
- First architectural decisions for our kernel.

Source code: [`ridhaos-part1/`](ridhaos-part1/)

### Part 2: From First Step to First Heartbeat

Our first working multitasking implementation on Cortex-M.

Topics:
- ARM Cortex-M registers.
- MSP and PSP.
- SysTick configuration.
- Hardware exception stack frame.
- Software context preservation.
- Task Control Blocks.
- Initial task stack construction.
- First context switch.

Source code: [`ridhaos-part2/`](ridhaos-part2)

### Part 3: Mission Control Takes Over: Meet PendSV

Building a modular RTOS kernel with deferred context switching.

Topics:
- PendSV exception and exception priorities.
- Separation of SysTick and context switching.
- Saving and restoring processor context (R4–R11).
- First task launch and exception return.
- Round-robin scheduler and modular kernel architecture.
- UART debugging and QEMU validation.

Source code: [`ridhaos-part3/`](ridhaos-part3/)


### Part 4: Learning to Wait: Not Every Astronaut Is Always Moving

Introducing scheduler-aware delays and task lifecycle management.

Topics:
- Task states: READY and DELAYED.
- Blocking delays and voluntary yielding.
- Tick-based wake-up mechanism.
- Periodic task execution.
- Idle task and low-power waiting (WFI).
- Critical sections and interrupt masking.
- System tick counter rollover.

Source code: [`ridhaos-part4/`](ridhaos-part4/)


### Part 5: Working Together in Space: Mutexes and Semaphores

Implementing synchronization and safe resource sharing between tasks.

Topics:
- Race conditions and mutual exclusion.
- Mutex ownership, locking and unlocking.
- Binary and counting semaphores.
- Task blocking and FIFO wait queues.
- Direct ownership transfer and semaphore grants.
- Producer-consumer synchronization.
- QEMU validation of concurrent task behavior.

Source code: [`ridhaos-part5/`](ridhaos-part5/)

### Bonus Article: Landing on Real Hardware: LPCXpresso55S69

Porting the RTOS from QEMU to the NXP LPC55S69 Cortex-M33 development board.

Topics:
- Cortex-M3 to Cortex-M33 porting.
- Device startup, vector table and flash/SRAM layout.
- Board clock, SysTick and PendSV adaptation.
- FLEXCOMM0 UART and GPIO LED heartbeat.
- Mutex-protected UART logging.
- Flash programming and hardware validation.

Source code: [`ridhaos-bonus/`](ridhaos-bonus/)
