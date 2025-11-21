#ifndef VECTOR_H
#define VECTOR_H

#include <stdint.h>
#include <stddef.h>
#include "VectorConfig.h"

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

typedef struct
{
    uint8_t *buffer;     // raw contiguous memory
    size_t element_size; // size of each element in bytes
    size_t size;         // number of valid elements
    size_t capacity;     // total slots in buffer
} Vector;

#if (configUSE_STATIC_ALLOCATION == 1)
#define VECTOR_STATIC(type, cap, name)         \
    typedef struct                             \
    {                                          \
        Vector base;                           \
        uint8_t storage[(cap) * sizeof(type)]; \
    } name;
#endif

/* Initialize Vector with provided buffer, element size, and capacity */
void Vector_Init(Vector *vec,
#if (configUSE_STATIC_ALLOCATION == 1)
                 void *storage,
#else
                 uint8_t *buffer,
#endif
                 size_t element_size, size_t capacity);
/* Vector status control functions */
size_t Vector_Size(const Vector *v);
size_t Vector_Capacity(const Vector *v);
unsigned char Vector_IsEmpty(const Vector *v);

/* Vector data manipulation functions */
unsigned char Vector_PushBack(Vector *v, const void *value);
unsigned char Vector_PopBack(Vector *v, void *out_value);
unsigned char Vector_Insert(Vector *v, size_t index, const void *value);
unsigned char Vector_Remove(Vector *v, size_t index, void *out_value);

/* Get/Peek Functions */
unsigned char Vector_Get(const Vector *v, size_t index, void *out);
unsigned char Vector_Set(Vector *v, size_t index, const void *value);
void *Vector_Data(Vector *v); // direct pointer
const void *Vector_ConstData(const Vector *v);

/* Memory Management Functions */
unsigned char Vector_Reserve(Vector *v, size_t new_capacity);
unsigned char Vector_Resize(Vector *v, size_t new_size, const void *default_value);
void Vector_Clear(Vector *v);
#if (configUSE_STATIC_ALLOCATION == 0)
void Vector_Free(Vector *v);
#endif

#endif // VECTOR_H