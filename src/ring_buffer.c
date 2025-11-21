#include "ring_buffer.h"
#if (configUSE_MEMORY_FUNCTIONS == 1)
#include <string.h> // memcpy, memset
#endif

/*
 * Ring Buffer (Circular Buffer) implementation
 * This implementation supports generic data types by using void pointers.
 * The user must provide a pre-allocated buffer and specify the size of each element.
 *
 * Reference implementation and explanation:
 * https://embeddedartistry.com/blog/2017/05/17/creating-a-circular-buffer-in-c-and-c/
 * https://serbayozkan.medium.com/g%C3%B6m%C3%BCl%C3%BC-sistemlerde-circular-ring-buffer-kullan%C4%B1m%C4%B1-ve-tasar%C4%B1m%C4%B1-8d3ae63c30e3
 *
 * author: Atalay PABUŞÇU
 */

void RingBuffer_Init(RingBuffer *rb,
#if (configUSE_STATIC_ALLOCATION == 1)
                     void *storage,
#else
                     uint8_t *buffer,
#endif
                     size_t element_size, size_t capacity)
{
    if ((!rb) || (element_size == 0) || (capacity == 0))
        return;

#if (configUSE_STATIC_ALLOCATION == 1)
    rb->buffer = (uint8_t *)storage;
#else
    rb->buffer = buffer;
#endif
    rb->element_size = element_size;
    rb->capacity = capacity;
    rb->head = 0;
    rb->tail = 0;
#if (configUSE_ISR_SAFE_DESIGN == 1)
#else
    rb->count = 0;
#endif
}

unsigned char RingBuffer_IsEmpty(const RingBuffer *rb)
{
#if (configUSE_ISR_SAFE_DESIGN == 1)
    return rb->head == rb->tail;
#else
    return (rb->count == 0);
#endif
}

unsigned char RingBuffer_IsFull(const RingBuffer *rb)
{
#if (configUSE_ISR_SAFE_DESIGN == 1)
    return ((rb->head + 1) % rb->capacity) == rb->tail;
#else
    return (rb->count == rb->capacity);
#endif
}

size_t RingBuffer_Size(const RingBuffer *rb)
{
#if (configUSE_ISR_SAFE_DESIGN == 1)
    if (rb->head >= rb->tail)
        return rb->head - rb->tail;

    return rb->capacity - (rb->tail - rb->head);
#else
    return rb->count;
#endif
}

size_t RingBuffer_Capacity(const RingBuffer *rb)
{
    return rb->capacity;
}

static inline void RingBuffer_WriteElement_(RingBuffer *rb, const void *element)
{
    unsigned char *dest_address = rb->buffer + (rb->head * rb->element_size);
#if (configUSE_MEMORY_FUNCTIONS == 1)
    memcpy(dest_address, element, rb->element_size);
#else
    for (size_t i = 0; i < rb->element_size; i++)
    {
        dest_address[i] = ((unsigned char *)element)[i];
    }
#endif
}

static inline void RingBuffer_ReadElement_(RingBuffer *rb, void *out_element)
{
    unsigned char *src_address = rb->buffer + (rb->tail * rb->element_size);
#if (configUSE_MEMORY_FUNCTIONS == 1)
    memcpy(out_element, src_address, rb->element_size);
#else
    for (size_t i = 0; i < rb->element_size; i++)
    {
        ((unsigned char *)out_element)[i] = src_address[i];
    }
#endif
}

unsigned char RingBuffer_Push(RingBuffer *rb, const void *element)
{
    unsigned char is_full = RingBuffer_IsFull(rb);
#if (configUSE_OVERWRITE_MODE == 0)
    if (is_full)
    {
        return 0; // false
    }
#endif

    RingBuffer_WriteElement_(rb, element);

    rb->head = (rb->head + 1) % rb->capacity;

#if (configUSE_OVERWRITE_MODE == 1)
    if (is_full)
    {
        rb->tail = (rb->tail + 1) % rb->capacity; // advance tail to overwrite oldest data, shift read index
    }
    else
#endif
    {
#if (configUSE_ISR_SAFE_DESIGN == 1)
#else
        rb->count++;
#endif
    }
    return 1; // true
}

unsigned char RingBuffer_Pop(RingBuffer *rb, void *out_element)
{
    if (RingBuffer_IsEmpty(rb))
    {
        return 0; // false
    }

    RingBuffer_ReadElement_(rb, out_element);

    rb->tail = (rb->tail + 1) % rb->capacity;
#if (configUSE_ISR_SAFE_DESIGN == 1)
#else
    rb->count--;
#endif
    return 1; // true
}

unsigned char RingBuffer_Front(const RingBuffer *rb, void *out_element)
{
    if (RingBuffer_IsEmpty(rb))
    {
        return 0; // false
    }

    RingBuffer_ReadElement_((RingBuffer *)rb, out_element); // cast away constness

    // No modification on head, tail, or count

    return 1; // true
}

unsigned char RingBuffer_GetAt(const RingBuffer *rb, size_t index, void *out_element)
{
    if (index >= RingBuffer_Size(rb))
    {
        return 0; // false
    }

    size_t real_index = (rb->tail + index) % rb->capacity;
    unsigned char *src_address = rb->buffer + (real_index * rb->element_size);
#if (configUSE_MEMORY_FUNCTIONS == 1)
    memcpy(out_element, src_address, rb->element_size);
#else
    for (size_t i = 0; i < rb->element_size; i++)
    {
        ((unsigned char *)out_element)[i] = src_address[i];
    }
#endif
    return 1; // true
}

size_t RingBuffer_GetRange(const RingBuffer *rb,
                           void *out_buffer,
                           size_t count)
{
    size_t available = RingBuffer_Size(rb);
    size_t to_copy = (count < available) ? count : available;

    for (size_t i = 0; i < to_copy; i++)
    {
        RingBuffer_GetAt(rb, i, (unsigned char *)out_buffer + (i * rb->element_size));
    }

    return to_copy;
}

/* =========================================================== */
/*                      ISR-safe Design                        */
/* =========================================================== */
#if (configUSE_ISR_SAFE_DESIGN == 1)
unsigned char RingBuffer_PushFromISR(RingBuffer *rb, const void *element)
{
    unsigned char is_full = RingBuffer_IsFull(rb);
    if (is_full)
    {
#if (configUSE_OVERWRITE_MODE == 0)
        return 0; // false
#endif

        rb->tail = (rb->tail + 1) % rb->capacity; // advance tail to overwrite oldest data, shift read index
    }

    RingBuffer_WriteElement_(rb, element);

    rb->head = (rb->head + 1) % rb->capacity;

    return 1; // true
}

unsigned char RingBuffer_PopFromISR(RingBuffer *rb, void *out_element)
{
    if (RingBuffer_IsEmpty(rb))
    {
        return 0; // false
    }

    RingBuffer_ReadElement_(rb, out_element);

    rb->tail = (rb->tail + 1) % rb->capacity;

    return 1; // true
}

#endif /* configUSE_ISR_SAFE_DESIGN == 1 */