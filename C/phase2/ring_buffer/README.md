# Ring Buffer in C

A fixed size, byte oriented circular buffer (FIFO) implemented in pure C,
using static memory and index wraparound with no dynamic allocation.

---

## Overview

A ring buffer stores data in a fixed array that wraps back to the start when
it reaches the end. A write index (head) and a read index (tail) chase each
other around the array, so removing data only moves an index and never shifts
elements. This project implements the structure with a count based approach to
tell a full buffer apart from an empty one, and tests it with full, empty, and
wraparound scenarios.

---

## Skills Demonstrated

- Circular buffer design with head, tail, and count tracking
- Index wraparound using the modulo operator
- Status code return values using an enum
- Output pointer parameters to return data and status together
- Const correctness for read only functions
- Fixed size static storage with no malloc
- Edge case testing for full, empty, and wraparound conditions
- Modular C code organization
- GCC compilation and debugging with -Wall -Wextra
- Version control with Git

---

## Technical Implementation

### Buffer Structure

```
RingBuffer struct
┌─────────────────────────────┐
│ uint8_t buffer[BUFFER_SIZE] │
│ size_t head   (write index) │
│ size_t tail   (read index)  │
│ size_t count  (items stored)│
└─────────────────────────────┘
```

### Wraparound Example

```
Array size 8, after pushing 1 to 6, popping 4, then pushing 7 to 10:

index:  0    1    2    3    4    5    6    7
       [9]  [10] [3]  [4]  [5]  [6]  [7]  [8]
                  ^         ^
                 head      tail
```

### Design Decisions

| Decision | Choice |
|----------|--------|
| Full versus empty | A count variable tracks stored items |
| Push when full | Rejected with RB_FULL, no data is overwritten |
| Pop when empty | Rejected with RB_EMPTY, output is untouched |
| Returning popped data | Output pointer carries the byte, return value carries the status |

### Core Functions

| Function | Description |
|----------|-------------|
| `rb_init(rb)` | Resets indices and clears the storage |
| `rb_is_empty(rb)` | Returns 1 when no items are stored |
| `rb_is_full(rb)` | Returns 1 when the buffer holds BUFFER_SIZE items |
| `rb_push(rb, data)` | Writes one byte at head and advances head with wraparound |
| `rb_pop(rb, &data)` | Reads one byte at tail and advances tail with wraparound |
| `rb_print(rb)` | Prints head, tail, count, and every slot in hex |

---

## Project Structure

```
ring_buffer/
├── ring_buffer.h    # Struct, status enum, function declarations
├── ring_buffer.c    # Buffer implementation
├── main.c           # Basic, full, empty, and wraparound tests
└── README.md        # Project documentation
```

---

## Build & Run

**Requirements:** GCC

```bash
gcc -Wall -Wextra -g main.c ring_buffer.c -o ring_buffer
./ring_buffer
```

---

## Sample Output

```
Popped: 0x0A (expected 0x0A, FIFO)
Full test PASSED
Empty test PASSED
head=2 tail=4 count=6
[0] 0x09  
[1] 0x0A  
[2] 0x03  <- head
[3] 0x04  
[4] 0x05  <- tail
[5] 0x06  
[6] 0x07  
[7] 0x08  
Wraparound test PASSED
```

The wraparound test ends with head smaller than tail, which confirms the
indices wrapped past the end of the array while the data still came out in
first in, first out order.