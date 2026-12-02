#ifndef WATCHPOINT_H
#define WATCHPOINT_H
#include <stdint.h>

#define DWT_CTRL        *(volatile uint32_t *)0xe0001000
#define DWT_COMP_0      *(volatile uint32_t *)0xe0001020
#define DWT_MASK_0      *(volatile uint32_t *)0xe0001024
#define DWT_FUNCTION_0  *(volatile uint32_t *)0xe0001028

void debug_dwt_init(void);

void debug_dwt_set(void *addr);

#endif