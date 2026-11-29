#include <stdio.h>

#include <Drivers/Uart.h>
#include <Include/Linuxium.h>

int putchar(int Character) {
  UartPutc(Character);
  return LinuxiumOk;
}
