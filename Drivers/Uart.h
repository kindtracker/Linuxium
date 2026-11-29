#pragma once
#include <stdint.h>

#define Uart0Base 0x09000000
#define UartReg(Offset) (*(volatile uint32_t *)(Uart0Base + (Offset)))
#define UartData UartReg(0x00)
#define UartFlags UartReg(0x18)
#define UartIBRD UartReg(0x24)
#define UartFBRD UartReg(0x28)
#define UartLCR_H UartReg(0x2C)
#define UartCR UartReg(0x30)

void InitializeUart(void);
void UartPutc(int Character);
