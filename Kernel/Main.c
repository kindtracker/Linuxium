#include <Drivers/RamFb.h>
#include <Drivers/Uart.h>
#include <Kernel/Terminal.h>

#include <stdint.h>
#include <stdio.h>

static uint8_t FrameBufferAddress[800 * 600 * 3] __attribute__((aligned(16)));
FrameBufferType FrameBuffer;
TerminalType Terminal;

void LinuxiumStart(void) {
  InitializeUart();
  InitializeRamFb((uint32_t)(uintptr_t)FrameBufferAddress, 800, 600);

  FrameBuffer.FrameBuffer = FrameBufferAddress;
  FrameBuffer.Width = 800;
  FrameBuffer.Height = 600;
  FrameBuffer.Bps = 3;

  InitializeTerminal(&FrameBuffer, &Terminal);

  for (int Idx = 0; Idx < 256; Idx++) {
    puts("Meow\n");
  }

  for (;;) {
  }
}
