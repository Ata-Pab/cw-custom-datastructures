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

#if (configUSE_STATIC_ALLOCATION == 1)
RINGBUFFER_STATIC(Point, STATIC_ALLOC_SIZE_1, StaticAllocatedIntRingBuffer)
#endif

int main()
{
#if (configUSE_STATIC_ALLOCATION == 1)
    // No need to define separate (dynamic) storage, use static allocation
    StaticAllocatedIntRingBuffer staticRb; // staticRb
    RingBuffer rb = staticRb.base; // No need to use it, just for example clarity (to make rb variable common)
#else
    Point storage[10];
    RingBuffer rb;
#endif

#if (configUSE_STATIC_ALLOCATION == 1)
    RingBuffer_Init(&rb, (uint8_t *)staticRb.storage, sizeof(Point), STATIC_ALLOC_SIZE_1);
#else
    RingBuffer_Init(&rb, (uint8_t *)storage, sizeof(Point), 10);
#endif

    Point p = {10, 20, "Point1"};
    RingBuffer_Push(&rb, &p);
    RingBuffer_Push(&rb, &(Point){30, 40, "Point2"});
    RingBuffer_Push(&rb, &(Point){50, 60, "Point3"});
    RingBuffer_Push(&rb, &(Point){70, 80, "Point4"});

    Point out;
    if (RingBuffer_Pop(&rb, &out))
    {
        printf("Popped: %d, %d, %s\n", out.x, out.y, out.TAG);
    }

    // Get current count of elements in the ring buffer
    size_t count = RingBuffer_Size(&rb);
    printf("Current count in ring buffer: %zu\n", count);

    // Get first element without removing it
    if (RingBuffer_Get(&rb, &out))
    {
        printf("Peeked: %d, %d, %s\n", out.x, out.y, out.TAG);
    }

    // Get range of elements
    if (RingBuffer_GetRange(&rb, (void *)&out, 2))
    {
        for (size_t i = 0; i < 2; i++)
        {
            printf("Range Get %zu: %d, %d, %s\n", i, ((Point *)&out)[i].x, ((Point *)&out)[i].y, ((Point *)&out)[i].TAG);
        }
    }

    return 0;
}
