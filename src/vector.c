#include "vector.h"
#if (configUSE_MEMORY_FUNCTIONS == 1)
#include <string.h> // memcpy, memset
#endif
#if (configUSE_STATIC_ALLOCATION == 0)
#include <stdlib.h> // malloc, realloc, free
#endif

/*
 * Generic Dynamic Array (Vector) implementation
 *
 * Supports:
 * - Static allocation (preallocated storage)
 * - Dynamic allocation (malloc/realloc)
 * - Generic element type via void*
 *
 * author: Atalay PABUŞÇU
 */

void Vector_Init(Vector *vec,
#if (configUSE_STATIC_ALLOCATION == 1)
                 void *storage,
#endif
                 size_t element_size, size_t capacity)
{
    if ((!vec) || (element_size == 0) || (capacity == 0))
        return;

    vec->element_size = element_size;
    vec->capacity = capacity;
    vec->size = 0;

#if (configUSE_STATIC_ALLOCATION == 1)
    vec->buffer = (uint8_t *)storage;
#else
    vec->buffer = (uint8_t *)malloc(element_size * capacity);
#endif
}

/* Vector status control functions */
size_t Vector_Size(const Vector *v)
{
    return v ? v->size : 0;
}

size_t Vector_Capacity(const Vector *v)
{
    return v ? v->capacity : 0;
}

unsigned char Vector_IsEmpty(const Vector *v)
{
    return v ? (v->size == 0) : 1;
}

static inline unsigned char Vector_IncreaCapacity_(Vector *v)
{
#if (configUSE_STATIC_ALLOCATION == 1)
    return 0; // cannot grow
#else
    size_t new_cap = (v->capacity == 0) ? 1 : (v->capacity * 2);
    if (!Vector_Reserve(v, new_cap))
        return 0;
#endif
}

/* Vector data manipulation functions */
unsigned char Vector_PushBack(Vector *v, const void *value)
{
    if (!v || !value)
    {
        return 0;
    }

    if (v->size == v->capacity)
    {
        if (!Vector_IncreaCapacity_(v))
        {
            return 0; // failed to increase capacity
        }
    }

#if (configUSE_MEMORY_FUNCTIONS == 1)
    memcpy(v->buffer + v->size * v->element_size, value, v->element_size);
#else
    for (size_t i = 0; i < v->element_size; i++)
    {
        v->buffer[v->size * v->element_size + i] = ((const unsigned char *)value)[i];
    }
#endif
    v->size++;

    return 1;
}

unsigned char Vector_PopBack(Vector *v, void *out_value)
{
    if (!v || v->size == 0)
        return 0;

    v->size--;

    if (out_value)
    {
#if (configUSE_MEMORY_FUNCTIONS == 1)
        memcpy(out_value,
               v->buffer + v->size * v->element_size,
               v->element_size);
#else
        for (size_t i = 0; i < v->element_size; i++)
        {
            ((unsigned char *)out_value)[i] = v->buffer[v->size * v->element_size + i];
        }
#endif
    }

    return 1;
}

// Insert at arbitrary index: shift forward
unsigned char Vector_Insert(Vector *v, size_t index, const void *value)
{
    if (!v || !value)
    {
        return 0;
    }
    if (index > v->size)
    {
        return 0; // invalid index
    }

    if (v->size == v->capacity)
    {
        if (!Vector_IncreaCapacity_(v))
        {
            return 0; // failed to increase capacity
        }
    }

#if (configUSE_MEMORY_FUNCTIONS == 1)
    // shift items
    memmove(
        v->buffer + (index + 1) * v->element_size,
        v->buffer + index * v->element_size,
        (v->size - index) * v->element_size);

    memcpy(v->buffer + index * v->element_size, value, v->element_size);
#else
    // Manual shift
    size_t i;
    for (i = v->size; i > index; i--)
    {
        // shift element at i-1 to i
        size_t j;
        for (j = 0; j < v->element_size; j++)
        {
            v->buffer[i * v->element_size + j] = v->buffer[(i - 1) * v->element_size + j];
        }
    }
#endif
    v->size++;

    return 1;
}

unsigned char Vector_Remove(Vector *v, size_t index, void *out_value)
{
}

/* Get/Peek Functions */
unsigned char Vector_Get(const Vector *v, size_t index, void *out)
{
    if (!v || !out || index >= v->size)
        return 0;

#if (configUSE_MEMORY_FUNCTIONS == 1)
    memcpy(out, v->buffer + index * v->element_size, v->element_size);
#else
    // Manual copy
    size_t i;
    for (i = 0; i < v->element_size; i++)
    {
        ((uint8_t *)out)[i] = v->buffer[index * v->element_size + i];
    }
#endif
    return 1;
}

unsigned char Vector_Set(Vector *v, size_t index, const void *value)
{
    if (!v || !value || index >= v->size)
        return 0;
#if (configUSE_MEMORY_FUNCTIONS == 1)
    memcpy(v->buffer + index * v->element_size, value, v->element_size);
#else
    // Manual copy
    size_t i;
    for (i = 0; i < v->element_size; i++)
    {
        v->buffer[index * v->element_size + i] = ((const uint8_t *)value)[i];
    }
#endif
    return 1;
}

void *Vector_Data(Vector *v)
{
    return v ? (void *)v->buffer : NULL;
}

const void *Vector_ConstData(const Vector *v)
{
    return v ? (const void *)v->buffer : NULL;
}

/* Memory Management Functions */
unsigned char Vector_Reserve(Vector *v, size_t new_capacity)
{
}

unsigned char Vector_Resize(Vector *v, size_t new_size, const void *default_value)
{
}

void Vector_Clear(Vector *v)
{
}

#if (configUSE_STATIC_ALLOCATION == 0)
void Vector_Free(Vector *v)
{
}
#endif