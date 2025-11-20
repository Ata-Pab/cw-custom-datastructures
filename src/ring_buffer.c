#include "ring_buffer.h"
#if (configUSE_MEMORY_FUNCTIONS == 1)
#include <string.h>
#endif

/*
 * Ring Buffer (Circular Buffer) implementation in C
 * This implementation supports generic data types by using void pointers.
 * The user must provide a pre-allocated buffer and specify the size of each element.
 *
 * Reference implementation and explanation:
 * https://embeddedartistry.com/blog/2017/05/17/creating-a-circular-buffer-in-c-and-c/
 * https://serbayozkan.medium.com/g%C3%B6m%C3%BCl%C3%BC-sistemlerde-circular-ring-buffer-kullan%C4%B1m%C4%B1-ve-tasar%C4%B1m%C4%B1-8d3ae63c30e3
 */

void RingBuffer_Init(RingBuffer *rb, uint8_t *buffer, size_t element_size, size_t capacity)
{
    rb->buffer = buffer;
    rb->element_size = element_size;
    rb->capacity = capacity;
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

unsigned char RingBuffer_IsEmpty(const RingBuffer *rb)
{
    return (rb->count == 0);
}

unsigned char RingBuffer_IsFull(const RingBuffer *rb)
{
    return (rb->count == rb->capacity);
}

size_t RingBuffer_Size(const RingBuffer *rb)
{
    return rb->count;
}

size_t RingBuffer_Capacity(const RingBuffer *rb)
{
    return rb->capacity;
}

unsigned char RingBuffer_Push(RingBuffer *rb, const void *element)
{
    if (rb->count == rb->capacity)
    {
        return 0; // false
    }

    unsigned char *dest_address = rb->buffer + (rb->head * rb->element_size);
#if (configUSE_MEMORY_FUNCTIONS == 1)
    memcpy(dest_address, element, rb->element_size);
#else
    for (size_t i = 0; i < rb->element_size; i++)
    {
        dest_address[i] = ((unsigned char *)element)[i];
    }
#endif

    rb->head = (rb->head + 1) % rb->capacity;
    rb->count++;
    return 1; // true
}

unsigned char RingBuffer_Pop(RingBuffer *rb, void *out_element)
{
    if (rb->count == 0)
    {
        return 0; // false
    }

    unsigned char *out_address = rb->buffer + (rb->tail * rb->element_size);
#if (configUSE_MEMORY_FUNCTIONS == 1)
    memcpy(out_element, out_address, rb->element_size);
#else
    for (size_t i = 0; i < rb->element_size; i++)
    {
        ((unsigned char *)out_element)[i] = out_address[i];
    }
#endif

    rb->tail = (rb->tail + 1) % rb->capacity;
    rb->count--;
    return 1; // true
}

unsigned char RingBuffer_Front(const RingBuffer *rb, void *out_element)
{
    if (rb->count == 0)
    {
        return 0; // false
    }

    unsigned char *out_address = rb->buffer + (rb->tail * rb->element_size);
#if (configUSE_MEMORY_FUNCTIONS == 1)
    memcpy(out_element, out_address, rb->element_size);
#else
    for (size_t i = 0; i < rb->element_size; i++)
    {
        ((unsigned char *)out_element)[i] = out_address[i];
    }
#endif

    // No modification on head, tail, or count

    return 1; // true
}