#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct
{
    uint8_t *buffer;     // raw storage pointer
    size_t element_size; // size of each item
    size_t capacity;     // number of items buffer can hold
    size_t head;         // write index
    size_t tail;         // read index
    size_t count;        // number of stored elements
} RingBuffer;

/* Initialize RingBuffer with provided buffer, element size, and capacity */
void RingBuffer_Init(RingBuffer *rb, uint8_t *buffer, size_t element_size, size_t capacity);

/* RingBuffer status control functions */
unsigned char RingBuffer_IsEmpty(const RingBuffer *rb);
unsigned char RingBuffer_IsFull(const RingBuffer *rb);
size_t RingBuffer_Size(const RingBuffer *rb);
size_t RingBuffer_Capacity(const RingBuffer *rb);

/* RingBuffer data manipulation functions */
bool RingBuffer_Push(RingBuffer *rb, const void *element);
bool RingBuffer_Pop(RingBuffer *rb, void *out_element);
bool RingBuffer_Front(const RingBuffer *rb, void *out_element);

#endif // RINGBUFFER_H