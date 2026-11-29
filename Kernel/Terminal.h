#pragma once
#include <Kernel/FrameBuffer.h>

typedef struct {
  char *Screen;
  size_t ScreenSize;
  uint32_t Width;
  uint32_t Height;
  uint32_t FontWidth;
  uint32_t FontHeight;
  uint32_t CursorX;
  uint32_t CursorY;
} TerminalType;

void InitializeTerminal(FrameBufferType *Fb, TerminalType *Terminal);
void TerminalRender(FrameBufferType *Fb, TerminalType *Terminal);
void TerminalPutChar(FrameBufferType *Fb, TerminalType *Terminal,
                     int Character);
void RenderCharacter(FrameBufferType *Fb, TerminalType *Terminal, int Character,
                     int X, int Y, uint32_t Color);
