#include <Drivers/Gic.h>
#include <Drivers/RamFb.h>
#include <Drivers/Uart.h>
#include <Kernel/Interrupts/Interrupts.h>
#include <Kernel/Terminal/Terminal.h>

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static uint8_t FrameBufferAddress[800 * 600 * 3] __attribute__((aligned(16)));
FrameBufferType FrameBuffer;
TerminalType Terminal;

void LinuxiumStart(void) {
  FrameBuffer.Width = 800;
  FrameBuffer.Height = 600;
  FrameBuffer.Bps = 3;

  InitializeTerminal(&FrameBuffer, &Terminal);

  printf("Linuxium v%s\n", LinuxiumVersionText);

  puts("Initializing Interrupts\n");
  InitializeInterrupts();

  puts("Initializing Uart\n");
  InitializeUart();

  puts("Initializing RamFb\n");
  InitializeRamFb((uint32_t)(uintptr_t)FrameBufferAddress, 800, 600);

  FrameBuffer.FrameBuffer = FrameBufferAddress;
  TerminalRender(&FrameBuffer, &Terminal);

  puts("Initializing Gic\n");
  InitializeGic();
  InitializeGicCpu();

  puts("Meow\n");

  for (;;) {
    asm volatile("wfi");
  }
}
