#include "ring_buffer.h"
#include <stdio.h>

// Milestone 2: reset indices and clear storage so the debug print is readable
void rb_init(RingBuffer *rb) {
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
    for (size_t i = 0; i < BUFFER_SIZE; i++) {
        rb->buffer[i] = 0;
    }
}

// Milestone 3: status checks only read the buffer, so the pointer is const
int rb_is_empty(const RingBuffer *rb) {
    return rb->count == 0;
}

int rb_is_full(const RingBuffer *rb) {
    return rb->count == BUFFER_SIZE;
}

// Milestone 4: write at head, then advance head with wraparound
RingStatus rb_push(RingBuffer *rb, uint8_t data) {
    if (rb_is_full(rb)) {
        return RB_FULL; // reject new data, nothing is changed
    }
    rb->buffer[rb->head] = data;
    rb->head = (rb->head + 1) % BUFFER_SIZE;
    rb->count++;
    return RB_OK;
}

// Milestone 5: read at tail through the output pointer, then advance tail
// The return value is already used for status, so the byte comes back via *data
RingStatus rb_pop(RingBuffer *rb, uint8_t *data) {
    if (rb_is_empty(rb)) {
        return RB_EMPTY; // nothing to read, nothing is changed
    }
    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % BUFFER_SIZE;
    rb->count--;
    return RB_OK;
}

// Milestone 6: dump state and contents, marking where head and tail point
void rb_print(const RingBuffer *rb) {
    printf("head=%zu tail=%zu count=%zu\n", rb->head, rb->tail, rb->count);
    for (size_t i = 0; i < BUFFER_SIZE; i++) {
        printf("[%zu] 0x%02X", i, rb->buffer[i]);
        if (i == rb->head) printf("  <- head");
        if (i == rb->tail) printf("  <- tail");
        printf("\n");
    }
    printf("\n");
}