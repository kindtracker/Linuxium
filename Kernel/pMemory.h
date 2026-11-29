#pragma once

#include <stddef.h>
#include <stdint.h>

#define PageSize 4096
#define TotalPages (128 * 1024 * 1024 / PageSize)
// #define TotalPages ((_HeapEnd - _HeapStart) / PageSize)
#define BitmapSize (TotalPages / 8)

extern uint8_t _HeapStart;
extern uint8_t _HeapEnd;

void *_Malloc(size_t Size);
void _Free(void *Pointer);
