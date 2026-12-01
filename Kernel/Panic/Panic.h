#pragma once
#include <Kernel/Helpers/Cpu.h>

#define StackSize 0x1000

void kPanic(CpuContext *Context, const char *Format, ...);
