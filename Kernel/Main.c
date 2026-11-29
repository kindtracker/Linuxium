#include <stdint.h>
#include <stdio.h>

#define LinuxiumOk 0
#define LinuxiumFail 1

#define Uart0Base 0x09000000
#define UartReg(Offset) (*(volatile uint32_t *)(Uart0Base + (Offset)))
#define UartData UartReg(0x00)
#define UartFlags UartReg(0x18)
#define UartIBRD UartReg(0x24)
#define UartFBRD UartReg(0x28)
#define UartLCR_H UartReg(0x2C)
#define UartCR UartReg(0x30)

void InitializeUart(void) {
  UartCR = 0;
  UartIBRD = 13;
  UartFBRD = 1;
  UartLCR_H = 0x70;
  UartCR = 0x101;
}

int putchar(int Character) {
  UartData = Character;
  while (UartFlags & (1 << 5))
    ;
  return LinuxiumOk;
}

int puts(const char *String) {
  while (*String) {
    putchar(*String);
    String++;
  }
  return LinuxiumOk;
}

void LinuxiumStart(void) {
  InitializeUart();

  puts("Meow\n");

  for (;;) {
    __asm__ volatile("");
  }
}
