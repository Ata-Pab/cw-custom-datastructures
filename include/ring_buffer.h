#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include <stdint.h>
#include <stddef.h>
#include "RingBufferConfig.h"

/*
 * Ring Buffer (Circular Buffer) implementation in C
 * This implementation supports generic data types by using void pointers.
 * The user must provide a pre-allocated buffer and specify the size of each element.
 *
 * Reference implementation and explanation:
 * https://embeddedartistry.com/blog/2017/05/17/creating-a-circular-buffer-in-c-and-c/
 * https://serbayozkan.medium.com/g%C3%B6m%C3%BCl%C3%BC-sistemlerde-circular-ring-buffer-kullan%C4%B1m%C4%B1-ve-tasar%C4%B1m%C4%B1-8d3ae63c30e3
 *
 * author: Atalay PABUŞÇU
 */

typedef struct
{
    uint8_t *buffer;     // raw storage pointer
    size_t element_size; // size of each item
    size_t capacity;     // number of items buffer can hold
    size_t head;         // write index
    size_t tail;         // read index
#if (configUSE_ISR_SAFE_DESIGN == 1)
#else
    size_t count; // number of stored elements
#endif
} RingBuffer;

#if (configUSE_STATIC_ALLOCATION == 1)
#define RINGBUFFER_STATIC(type, capacity, name)     \
    typedef struct                                  \
    {                                               \
        RingBuffer base;                            \
        uint8_t storage[(capacity) * sizeof(type)]; \
    } name;
#endif

/* Initialize RingBuffer with provided buffer, element size, and capacity */
void RingBuffer_Init(RingBuffer *rb,
#if (configUSE_STATIC_ALLOCATION == 1)
                     void *storage,
#else
                     uint8_t *buffer,
#endif
                     size_t element_size, size_t capacity);

/* RingBuffer status control functions */
unsigned char RingBuffer_IsEmpty(const RingBuffer *rb);
unsigned char RingBuffer_IsFull(const RingBuffer *rb);
size_t RingBuffer_Size(const RingBuffer *rb);
size_t RingBuffer_Capacity(const RingBuffer *rb);

/* RingBuffer data manipulation functions */
unsigned char RingBuffer_Push(RingBuffer *rb, const void *element);
unsigned char RingBuffer_Pop(RingBuffer *rb, void *out_element);
unsigned char RingBuffer_Front(const RingBuffer *rb, void *out_element);

/* Get/Peek Functions */
static inline unsigned char RingBuffer_Get(const RingBuffer *rb, void *out_element)
{
    return RingBuffer_Front(rb, out_element); // alias for Front
}

unsigned char RingBuffer_GetAt(const RingBuffer *rb, size_t index, void *out_element);
size_t RingBuffer_GetRange(const RingBuffer *rb,
                           void *out_buffer,
                           size_t count); // returns copied element count

#if (configUSE_ISR_SAFE_DESIGN == 1)
unsigned char RingBuffer_PushFromISR(RingBuffer *rb, const void *element);
unsigned char RingBuffer_PopFromISR(RingBuffer *rb, void *out_element);
#endif

#endif // RINGBUFFER_H