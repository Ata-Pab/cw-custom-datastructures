#include <stdio.h>
#include "ring_buffer.h"

/*
 * Main file for testing Ring Buffer implementation
 * This file is used to create test cases and demonstrate the functionality
 * of the Ring Buffer defined in ring_buffer.h and implemented in ring_buffer.c
 * 
 * Create Point structure and use RingBuffer to store Point elements.
 * Demonstrates initialization, pushing, and popping elements.
 */

typedef struct
{
    int x;
    int y;
    const char *TAG;
} Point;

int main()
{
    Point storage[10];
    RingBuffer rb;

    RingBuffer_Init(&rb, (uint8_t *)storage, sizeof(Point), 10);

    Point p = {10, 20, "Point1"};
    RingBuffer_Push(&rb, &p);

    Point out;
    if (RingBuffer_Pop(&rb, &out))
    {
        printf("Popped: %d, %d, %s\n", out.x, out.y, out.TAG);
    }

    return 0;
}
