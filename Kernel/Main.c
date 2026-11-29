#include <Drivers/RamFb.h>
#include <Drivers/Uart.h>
#include <Kernel/FrameBuffer.h>

#include <stdint.h>
#include <stdio.h>

static uint8_t FrameBufferAddress[800 * 600 * 3] __attribute__((aligned(16)));
static FrameBufferType FrameBuffer;

void LinuxiumStart(void) {
  InitializeUart();
  InitializeRamFb((uint32_t)(uintptr_t)FrameBufferAddress, 800, 600);

  FrameBuffer.FrameBuffer = FrameBufferAddress;
  FrameBuffer.Width = 800;
  FrameBuffer.Height = 600;
  FrameBuffer.Bps = 3;

  puts("Meow\n");

  for (;;) {
  }
}
