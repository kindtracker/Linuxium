#include "Input/Keyboard.h"
#include <Drivers/Gic.h>
#include <Drivers/RamFb.h>
#include <Drivers/Uart.h>
#include <Drivers/VirtIo.h>
#include <Kernel/Helpers/Cpu.h>
#include <Kernel/Input/Keyboard.h>
#include <Kernel/Interrupts/Interrupts.h>
#include <Kernel/Panic/Panic.h>
#include <Kernel/Terminal/Terminal.h>

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static uint8_t FrameBufferAddress[800 * 600 * 3] __attribute__((aligned(16)));
FrameBufferType FrameBuffer;
TerminalType Terminal;

void LinuxiumStart(uint32_t DeviceTreeAddress) {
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

  puts("Initializing VirtIo\n");
  InitializeVirtIo();

  const uint8_t *DeviceTree = (const uint8_t *)(uintptr_t)DeviceTreeAddress;

  if (DeviceTree[0] != 0xD0 || DeviceTree[1] != 0x0D || DeviceTree[2] != 0xFE ||
      DeviceTree[3] != 0xED) {
    CpuContext *Context = CaptureCurrent();
    kPanic(Context, "Invalid device tree");
    for (;;) {
      asm volatile("wfi");
    }
  }

  puts("Meow\n");

  while (true) {
    KeyboardPoll();
  }

  for (;;) {
    asm volatile("wfi");
  }
}
