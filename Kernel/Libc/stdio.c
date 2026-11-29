#include <stdio.h>

#include <Drivers/Uart.h>
#include <Include/Linuxium.h>
#include <Kernel/Graphics/FrameBuffer.h>
#include <Kernel/Terminal/Terminal.h>

extern FrameBufferType FrameBuffer;
extern TerminalType Terminal;

int putchar(int Character) {
  UartPutc(Character);
  TerminalPutChar(&FrameBuffer, &Terminal, Character);
  return LinuxiumOk;
}
