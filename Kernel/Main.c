#include <Drivers/RamFb.h>
#include <Drivers/Uart.h>

#include <stdint.h>
#include <stdio.h>

static uint8_t FrameBuffer[800 * 600 * 3] __attribute__((aligned(16)));

void LinuxiumStart(void) {
  InitializeUart();

  puts("Meow\n");

  InitializeRamFb((uint32_t)(uintptr_t)FrameBuffer, 800, 600);

  puts("Nya\n");

  for (;;) {
  }
}
