#include <stdio.h>

#include <Drivers/Uart.h>
#include <Include/Linuxium.h>

int putchar(int Character) {
  UartPutc(Character);
  return LinuxiumOk;
}

int puts(const char *String) {
  while (*String) {
    putchar(*String);
    String++;
  }
  return LinuxiumOk;
}
