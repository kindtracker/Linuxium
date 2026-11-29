#include <Kernel/Interrupts/Interrupts.h>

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

static void PrintRegisters(const char *Name) {
  printf("Kerenel panic - %s\n", Name);
  printf("CPSR: %08x\n", ReadCPSR());
  printf("SPSR: %08x\n", ReadSPSR());
  printf("SP:   %08x\n", ReadSP());
  printf("LR:   %08x\n", ReadLR());
}

void ExceptionUndefined(void) { PrintRegisters("Undefined instruction"); }

void ExceptionPrefetchAbort(void) {
  PrintRegisters("Prefetch Abort");
  printf("IFAR: %08x\n", ReadIFAR());
  printf("IFSR: %08x\n", ReadIFSR());
}

void ExceptionDataAbort(void) {
  PrintRegisters("Data abort");
  printf("DFAR: %08x\n", ReadDFAR());
  printf("DFSR: %08x\n", ReadDFSR());
}

void ExceptionReserved(void) { PrintRegisters("Reserved exception"); }

void ExceptionIrq(void) { PrintRegisters("Irq"); }

void ExceptionFiq(void) { PrintRegisters("Fiq"); }

uint32_t ExceptionSvc(uint32_t *Instruction) {
  uint32_t Value = *Instruction;
  uint32_t Number = Value & 0x00FFFFFF;

  PrintRegisters("Svc");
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
