#include <stdio.h>

#include <Drivers/Uart.h>

void LinuxiumStart(void) {
  InitializeUart();

  puts("Meow\n");

  for (;;) {
    __asm__ volatile("");
  }
}
