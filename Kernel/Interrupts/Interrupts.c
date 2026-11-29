#include <Kernel/Interrupts/Interrupts.h>

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

extern void ExceptionVectors(void);

static uint32_t ReadCPSR(void) {
  uint32_t Value;
  __asm__ volatile("mrs %0, cpsr" : "=r"(Value));
  return Value;
}

static uint32_t ReadSPSR(void) {
  uint32_t Value;
  __asm__ volatile("mrs %0, spsr" : "=r"(Value));
  return Value;
}

static uint32_t ReadSP(void) {
  uint32_t Value;
  __asm__ volatile("mov %0, sp" : "=r"(Value));
  return Value;
}

static uint32_t ReadLR(void) {
  uint32_t Value;
  __asm__ volatile("mov %0, lr" : "=r"(Value));
  return Value;
}

static uint32_t ReadDFAR(void) {
  uint32_t Value;
  __asm__ volatile("mrc p15, 0, %0, c6, c0, 0" : "=r"(Value));
  return Value;
}

static uint32_t ReadDFSR(void) {
  uint32_t Value;
  __asm__ volatile("mrc p15, 0, %0, c5, c0, 0" : "=r"(Value));
  return Value;
}

static uint32_t ReadIFAR(void) {
  uint32_t Value;
  __asm__ volatile("mrc p15, 0, %0, c6, c0, 2" : "=r"(Value));
  return Value;
}

static uint32_t ReadIFSR(void) {
  uint32_t Value;
  __asm__ volatile("mrc p15, 0, %0, c5, c0, 1" : "=r"(Value));
  return Value;
}

static void PrintException(const char *Name) {
  puts("\nKernel panic!");

  printf("CPSR: %08" PRIx32 "\n", ReadCPSR());
  printf("SPSR: %08" PRIx32 "\n", ReadSPSR());
  printf("SP:   %08" PRIx32 "\n", ReadSP());
  printf("LR:   %08" PRIx32 "\n", ReadLR());

  printf("\nException: %s\n", Name);
}

void ExceptionUndefined(void) { PrintException("Undefined instruction"); }

void ExceptionPrefetchAbort(void) {
  puts("\nKernel panic!");

  printf("CPSR: %08" PRIx32 "\n", ReadCPSR());
  printf("SPSR: %08" PRIx32 "\n", ReadSPSR());
  printf("SP:   %08" PRIx32 "\n", ReadSP());
  printf("LR:   %08" PRIx32 "\n", ReadLR());

  printf("IFAR: %08" PRIx32 "\n", ReadIFAR());
  printf("IFSR: %08" PRIx32 "\n", ReadIFSR());

  puts("\nException: Prefetch Abort");
}

void ExceptionDataAbort(uint32_t *ExceptionFrame) {
  puts("\nKernel panic!");

  printf("CPSR: %08" PRIx32 "\n", ReadCPSR());
  printf("SPSR: %08" PRIx32 "\n", ReadSPSR());
  printf("SP:   %08" PRIx32 "\n", ReadSP());
  printf("LR:   %08" PRIx32 "\n", ReadLR());

  printf("Fault PC:   %08" PRIx32 "\n", ExceptionFrame[0]);
  printf("Fault CPSR: %08" PRIx32 "\n", ExceptionFrame[1]);
  printf("DFAR:       %08" PRIx32 "\n", ReadDFAR());
  printf("DFSR:       %08" PRIx32 "\n", ReadDFSR());

  puts("\nException: Data Abort");
}

void ExceptionReserved(void) { PrintException("Reserved exception"); }

void ExceptionIrq(void) { PrintException("IRQ"); }

void ExceptionFiq(void) { PrintException("FIQ"); }

uint32_t ExceptionSvc(uint32_t *Instruction) {
  uint32_t Value = *Instruction;
  uint32_t Number = Value & 0x00FFFFFF;

  printf("Instruction: %08x\n", Value);
  printf("Svc number:  %08x\n", Number);

  switch (Number) {
  case 0:
    puts("Svc: Nya\n");
    return 0;

  default:
    puts("Svc: Meow\n");
    return (uint32_t)-1;
  }
}

void InitializeInterrupts(void) {
  uintptr_t Address = (uintptr_t)ExceptionVectors;

  printf("Exception vector address: %08x\n", (uint32_t)Address);

  __asm__ volatile("mcr p15, 0, %0, c12, c0, 0\n"
                   "dsb sy\n"
                   "isb sy\n"
                   :
                   : "r"(Address)
                   : "memory");

  puts("Exception vectors initialized\n");
}
