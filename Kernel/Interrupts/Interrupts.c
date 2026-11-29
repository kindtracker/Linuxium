#include <Kernel/Interrupts/Interrupts.h>
#include <Libc/stdio.h>

extern void ExceptionVectors(void);

void ExceptionUndefined(void) { puts("Exception: Undefined instruction\n"); }
void ExceptionPrefetchAbort(void) { puts("Exception: Prefetch abort\n"); }
void ExceptionDataAbort(void) { puts("Exception: Data abort\n"); }
void ExceptionReserved(void) { puts("Exception: Reserved\n"); }
void ExceptionIrq(void) { puts("Exception: Irq\n"); }
void ExceptionFiq(void) { puts("Exception: Fiq\n"); }

uint32_t ExceptionSvc(uint32_t *Instruction) {
  uint32_t Number = *Instruction & 0x00FFFFFF;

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

  __asm__ volatile("mcr p15, 0, %0, c12, c0, 0\n"
                   "dsb sy\n"
                   "isb sy\n"
                   :
                   : "r"(Address)
                   : "memory");
}
