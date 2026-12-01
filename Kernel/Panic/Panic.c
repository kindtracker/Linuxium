#include <Kernel/Helpers/Cpu.h>
#include <Kernel/Panic/Panic.h>

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

void kPanic(CpuContext *Context, const char *Format, ...) {
  puts("\nKernel panic!\n");

  puts("Reason: ");

  va_list Arguments;
  va_start(Arguments, Format);
  vprintf(Format, Arguments);
  va_end(Arguments);

  if (Context != NULL) {
    uint32_t CpuMode = Context->Cpsr & 0x1F;

    printf("\nCpu Mode: %s\n", GetCpuModeName(CpuMode));
    putchar('\n');
    PrintCpuContext(Context);
    putchar('\n');
    PrintStack(Context->Sp, 128);
  }

  for (;;) {
    asm volatile("cpsid if");
    asm volatile("wfi");
  }
}
