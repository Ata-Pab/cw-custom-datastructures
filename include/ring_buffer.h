#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct {
    uint8_t* buffer;       // raw storage pointer
    size_t element_size;   // size of each item
    size_t capacity;       // number of items buffer can hold
    size_t head;           // write index
    size_t tail;           // read index
    size_t count;          // number of stored elements
} RingBuffer;

#endif // RINGBUFFER_H