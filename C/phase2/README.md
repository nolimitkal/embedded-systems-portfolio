# Phase 2: Communication and Protocols (Simulation)

Pure C simulation projects focused on how embedded systems move and buffer
data. No hardware required, everything runs with GCC.

---

## Purpose

Phase 1 built the core language and memory skills. Phase 2 applies them to
communication, covering how frames are structured, how conflicts are resolved,
how errors are detected, and how incoming data is stored safely until it can be
processed. These are the same ideas I will later apply on real STM32 hardware.

---

## Projects

| Project | Concept | Status |
|---------|---------|--------|
| [CAN Bus Simulator](can_bus_simulator/) | Frame structure, multi node arbitration | Complete |
| [UART Simulator](uart_simulator/) | Frame encoding, decoding, parity error detection | Complete |
| [Ring Buffer](ring_buffer/) | Circular FIFO, wraparound, full and empty handling | Complete |

---

## Skills Built

- Protocol frame design with structs and fixed width types
- Bitwise operations for building and parsing frames
- Arbitration and parity based error detection logic
- Circular buffer design and index wraparound
- Edge case testing and defensive return codes
- Modular C code organization
- Version control with Git

---

## Build & Run

Each project compiles with GCC:

```bash
gcc -Wall -Wextra -g main.c <source>.c -o output
./output
```

---

## Next Phase

[Phase 3: RTOS and System Concepts](../phase3/)