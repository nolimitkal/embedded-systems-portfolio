// TODO: Add header guard (RING_BUFFER_H)
#ifndef RING_BUFFER_H
#define RING_BUFFER_H

// TODO: Include stdint.h and stddef.h
#include <stdint.h>
#include <stddef.h> // Include stddef.h for size_t

// TODO: Define BUFFER_SIZE as 8 using #define
#define BUFFER_SIZE 8


// TODO: Define an enum called RingStatus with three values:
//       - RB_OK
//       - RB_FULL
//       - RB_EMPTY
//       Use typedef so it can be used as RingStatus
typedef enum {
    RB_OK,
    RB_FULL,
    RB_EMPTY
} RingStatus;

// TODO: Define a struct called RingBuffer with these fields:
//       - uint8_t buffer[BUFFER_SIZE]
//       - size_t head    (next write position)
//       - size_t tail    (next read position)
//       - size_t count   (number of items stored)
//       Use typedef so it can be used as RingBuffer
typedef struct {
    uint8_t buffer[BUFFER_SIZE];
    size_t head;
    size_t tail;
    size_t count;
} RingBuffer;


void rb_init(RingBuffer *rb);
int rb_is_empty(const RingBuffer *rb);
int rb_is_full(const RingBuffer *rb);
RingStatus rb_push(RingBuffer *rb, uint8_t data);
RingStatus rb_pop(RingBuffer *rb, uint8_t *data);
void rb_print(const RingBuffer *rb);

#endif // RING_BUFFER_H