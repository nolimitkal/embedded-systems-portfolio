#include "ring_buffer.h"
#include <stdio.h>

int main(void) {
    RingBuffer rb;
    uint8_t value;
    rb_init(&rb);

    // Milestone 7: basic push and pop
    printf("=== Basic push and pop ===\n");
    rb_push(&rb, 0x0A);
    rb_push(&rb, 0x0B);
    rb_push(&rb, 0x0C);
    rb_print(&rb);

    if (rb_pop(&rb, &value) == RB_OK) {
        printf("Popped: 0x%02X (expected 0x0A, FIFO)\n\n", value);
    }
    rb_print(&rb);

    // Milestone 8: test full
    printf("=== Test: full ===\n");
    rb_init(&rb);
    int all_ok = 1;
    for (uint8_t i = 0; i < BUFFER_SIZE; i++) {
        if (rb_push(&rb, i) != RB_OK) {
            all_ok = 0;
        }
    }
    if (all_ok && rb_push(&rb, 0xFF) == RB_FULL) {
        printf("Full test PASSED\n\n");
    } else {
        printf("Full test FAILED\n\n");
    }

    // Test empty (buffer is full from the previous test)
    printf("=== Test: empty ===\n");
    while (!rb_is_empty(&rb)) {
        rb_pop(&rb, &value);
    }
    if (rb_pop(&rb, &value) == RB_EMPTY) {
        printf("Empty test PASSED\n\n");
    } else {
        printf("Empty test FAILED\n\n");
    }

    // Test wraparound: push 6, pop 4, push 4 more
    printf("=== Test: wraparound ===\n");
    rb_init(&rb);
    for (uint8_t i = 1; i <= 6; i++) {
        rb_push(&rb, i);
    }
    for (int i = 0; i < 4; i++) {
        rb_pop(&rb, &value);
    }
    for (uint8_t i = 7; i <= 10; i++) {
        rb_push(&rb, i);
    }
    rb_print(&rb); // head should now be 2 and tail 4, so head < tail

    // Values 1 to 4 were already popped, so 5 through 10 remain in order
    int order_ok = 1;
    uint8_t expected = 5;
    while (!rb_is_empty(&rb)) {
        rb_pop(&rb, &value);
        if (value != expected) {
            order_ok = 0;
        }
        expected++;
    }
    if (order_ok && expected == 11) {
        printf("Wraparound test PASSED\n");
    } else {
        printf("Wraparound test FAILED\n");
    }

    return 0;
}