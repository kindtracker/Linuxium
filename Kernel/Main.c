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

void TestSvc(void) {
  __asm__ volatile("svc #0\n"
                   "nop\n");
}

void LinuxiumStart(void) {
  FrameBuffer.FrameBuffer = NULL;
  FrameBuffer.Width = 800;
  FrameBuffer.Height = 600;
  FrameBuffer.Bps = 3;

  InitializeTerminal(&FrameBuffer, &Terminal);

  puts("Initializing interrupts\n");
  InitializeInterrupts();
  puts("Initializing Uart\n");
  InitializeUart();
  puts("Initializing RamFb\n");
  InitializeRamFb((uint32_t)(uintptr_t)FrameBufferAddress, 800, 600);

  FrameBuffer.FrameBuffer = FrameBufferAddress;

  TestSvc();
  puts("After SVC\n");

  for (int Idx = 0; Idx < 256; Idx++) {
    puts("Meow\n");
  }

  for (;;) {
  }
}
