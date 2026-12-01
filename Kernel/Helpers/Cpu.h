#pragma once
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef struct {
  uint32_t R[13];
  uint32_t Sp;
  uint32_t Lr;
  uint32_t Pc;
  uint32_t Cpsr;
  uint32_t Spsr;
} CpuContext;

void CaptureUndefinedContext(void);
void CapturePrefetchAbortContext(void);
void CaptureDataAbortContext(void);
void CaptureIrqContext(void);
void CaptureFiqContext(void);
void CaptureSvcContext(void);
CpuContext *CaptureCurrent(void);

static uint32_t GetCpuMode(void) {
  uint32_t Cpsr;
  asm volatile("mrs %0, cpsr" : "=r"(Cpsr));
  return Cpsr & 0x1F;
}

static const char *GetCpuModeName(uint32_t CpuMode) {
  switch (CpuMode) {
  case 0x10:
    return "User";
  case 0x11:
    return "Fiq";
  case 0x12:
    return "Irq";
  case 0x13:
    return "Svc";
  case 0x17:
    return "Abt";
  case 0x1B:
    return "Und";
  case 0x1F:
    return "System";
  default:
    return "Unknown";
  }
}

static void PrintCpuContext(const CpuContext *Context) {
  const char *Names[] = {"R0",  "R1", "R2", "R3", "R4",   "R5",
                         "R6",  "R7", "R8", "R9", "R10",  "R11",
                         "R12", "SP", "LR", "PC", "CPSR", "SPSR"};

  const uint32_t Values[] = {Context->R[0],  Context->R[1],  Context->R[2],
                             Context->R[3],  Context->R[4],  Context->R[5],
                             Context->R[6],  Context->R[7],  Context->R[8],
                             Context->R[9],  Context->R[10], Context->R[11],
                             Context->R[12], Context->Sp,    Context->Lr,
                             Context->Pc,    Context->Cpsr,  Context->Spsr};

  for (uint32_t Idx = 0; Idx < 18; Idx++) {
    printf("%s:", Names[Idx]);

    for (size_t Padding = strlen(Names[Idx]); Padding < 4; Padding++) {
      putchar(' ');
    }

    printf(" 0x%08X", Values[Idx]);

    if (Idx % 3 == 2 || Idx == 17) {
      putchar('\n');
    } else {
      printf("  ");
    }
  }
}

static void PrintStack(uint32_t StackPointer, uint32_t WordCount) {
  const uint32_t *Stack = (const uint32_t *)(uintptr_t)StackPointer;

  for (uint32_t Idx = 0; Idx < WordCount; Idx++) {
    if (Idx % 4 == 0) {
      printf("0x%08X: ", StackPointer + Idx * 4);
    }

    printf("%08X ", Stack[Idx]);

    if (Idx % 4 == 3 || Idx == WordCount - 1) {
      putchar('\n');
    }
  }
}
