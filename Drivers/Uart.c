#include <Drivers/Uart.h>

void InitializeUart(void) {
  UartCR = 0;
  UartIBRD = 13;
  UartFBRD = 1;
  UartLCR_H = 0x70;
  UartCR = 0x101;
}

void UartPutc(int Character) {
  if (Character == '\n') {
    UartPutc('\r');
  }

  UartData = Character;
  while (UartFlags & (1 << 5))
    ;
}
