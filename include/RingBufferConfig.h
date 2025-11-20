/*
 * RingBufferConfig.h
 *
 * Configuration options for Ring Buffer implementation
 * This file allows users to customize Ring Buffer variable behavior across initialization and runtime.
 * 
 * Static Allocation (configUSE_STATIC_ALLOCATION)
 * Use static memory allocation for the buffer storage instead of dynamic allocation (malloc).
 * 
 * Memory Functions (configUSE_MEMORY_FUNCTIONS)
 * Use memory functions like memcpy, memset from standard string library
 * 
 * Overwrite Mode (configUSE_OVERWRITE_MODE)
 * Enable overwrite on full buffer when pushing new elements: Not rejecting push when full
 *
 * ISR-safe SPSC Design (configUSE_ISR_SAFE_DESIGN)
 * Single Producer (ISR or main task)
 * Single Consumer (opposite side)
 * Perfect for UART RX interrupt -> main loop
 * No locks/mutexes needed
 * We rely on: Atomic head/tail updates 
 * Store ordering: write element -> move head
 */

#define configUSE_STATIC_ALLOCATION 1 /* Static memory allocation */
#define configUSE_MEMORY_FUNCTIONS 0  /* Use memory functions like memcpy, memset from standard string library */
#define configUSE_OVERWRITE_MODE 0    /* Enable overwrite on full buffer when pushing new elements */
#define configUSE_ISR_SAFE_DESIGN 0   /* Make Ring Buffer operations safe for use in Interrupt Service Routines (ISRs) */