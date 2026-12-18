# RTOS Kernel Simulator with Interrupts in C

A preemptive real-time kernel simulator written in pure C. It models
priority-based task scheduling, context switching, and interrupt handling
using fixed-size static memory and no dynamic allocation.

**Status:** In planning

---

## Overview

Real-time operating systems decide which task runs, when it runs, and how
quickly the system responds to hardware events. This project builds a
simplified kernel in software to study those mechanisms directly: a
scheduler that always runs the highest priority ready task, and an interrupt
system that can preempt any task, including another interrupt of lower
priority.

---

## Skills Demonstrated

- Priority-based preemptive scheduling
- Task Control Block (TCB) design with fixed-size static allocation
- Context switching between simulated tasks
- Interrupt Vector Table (IVT) design and ISR dispatch
- Nested interrupt priorities and interrupt masking
- Critical sections and task synchronization
- Analysis of priority inversion, deadlock, and nested ISR edge cases
- Deterministic, bounded-latency design
- Function pointer tables, enums, and structs
- Build tooling with CMake and debugging with GDB
- Version control with Git

---

## Technical Design

### Kernel Architecture

```
┌────────────────────────────────────────────┐
│                  Scheduler                 │
│   picks highest priority READY task        │
├──────────────┬─────────────────────────────┤
│  Task Table  │   Interrupt Vector Table    │
│  (static     │   (array of ISR function    │
│   TCBs)      │    pointers)                │
├──────────────┴─────────────────────────────┤
│  Simulated tick timer, masking, and        │
│  critical section control                  │
└────────────────────────────────────────────┘
```

### Task States

```
        scheduled
READY ───────────────► RUNNING
  ▲                       │
  │ unblocked             │ waits on event or delay
  │                       ▼
  └────────────────── BLOCKED
```

### Planned Data Structures

| Structure | Purpose |
|-----------|---------|
| `TCB` | Holds task ID, priority, state, and saved context for one task |
| `TaskState` enum | READY, RUNNING, BLOCKED |
| IVT | Fixed array of ISR function pointers indexed by interrupt number |
| Interrupt mask | Bit field controlling which interrupts are currently enabled |

### Design Decisions

| Decision | Choice |
|----------|--------|
| Memory | Fixed-size static TCB array, no malloc |
| Task count | 4 simulated tasks |
| Context switching | Simulated by saving and restoring task state at each simulated tick, since real stack switching is hardware specific |
| Preemption | Checked on every simulated tick and on every interrupt return |
| Interrupt priority | Higher priority interrupts preempt lower priority ISRs |

---

## Milestones

- [ ] Define TCB, task state enum, and kernel constants
- [ ] Implement task creation using static TCBs
- [ ] Implement priority-based scheduler
- [ ] Implement simulated tick and context switch
- [ ] Define IVT and ISR registration
- [ ] Implement interrupt dispatch and masking
- [ ] Implement nested interrupts with priorities
- [ ] Implement critical sections
- [ ] Test priority inversion scenario
- [ ] Test deadlock scenario
- [ ] Test nested ISR edge cases
- [ ] Measure and report worst case response latency

---

## Planned Verification

| Scenario | What it proves |
|----------|----------------|
| Higher priority task becomes ready | It preempts the running task on the next tick |
| Interrupt fires during a task | ISR runs, then the scheduler resumes the correct task |
| Low priority ISR interrupted by high priority ISR | Nesting and priority rules work |
| Interrupt fires inside a critical section | It is deferred until the section ends |
| Low priority task holds a resource needed by a high priority task | Priority inversion is detected and handled |
| Two tasks wait on each other's resources | Deadlock is detected |

---

## Project Structure

```
rtos_kernel_simulator/
├── scheduler.h     # TCB, task states, scheduler declarations
├── scheduler.c     # Task creation, scheduling, context switching
├── interrupts.h    # IVT, masking, ISR declarations
├── interrupts.c    # Interrupt dispatch, nesting, critical sections
├── main.c          # Creates tasks, fires interrupts, runs test scenarios
└── README.md       # Project documentation
```

---

## Build & Run

**Requirements:** GCC, CMake, GDB

Quick build with GCC:

```bash
gcc -Wall -Wextra -g main.c scheduler.c interrupts.c -o rtos_sim
./rtos_sim
```

CMake build is added once the project has a `CMakeLists.txt`.

---

## Sample Output

Added once the kernel runs.