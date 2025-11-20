/*
 * RingBufferConfig.h
 *
 * Configuration options for Ring Buffer implementation
 * This file allows users to customize Ring Buffer variable behavior across initialization and runtime.
 *
 */

#define configUSE_STATIC_ALLOCATION 1 /* Static memory allocation */
#define configUSE_MEMORY_FUNCTIONS 1  /* Use memory functions like memcpy, memset from standard string library */