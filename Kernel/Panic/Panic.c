#include <Kernel/Helpers/Cpu.h>
#include <Kernel/Panic/Panic.h>

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>

void kPanic(const CpuContext *Context, const char *Format, ...) {
  puts("\nKernel panic!\n");

  va_list Arguments;
  va_start(Arguments, Format);
  vprintf(Format, Arguments);
  va_end(Arguments);

  if (Context != NULL) {
    uint32_t CpuMode = Context->Cpsr & 0x1F;

    printf("\nCpu Mode: %s\n", GetCpuModeName(CpuMode));

    PrintCpuContext(Context);
    PrintStack(Context->Sp, 128);
  }

  for (;;) {
    asm volatile("cpsid if");
    asm volatile("wfi");
  }
}
