#include <Kernel/Graphics/Font.h>
#include <Kernel/Graphics/FrameBuffer.h>
#include <Kernel/Terminal/Terminal.h>

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define TerminalForeground _Color(255, 255, 255)
#define TerminalBackground _Color(0, 0, 0)

static char TerminalScreen[60][80] = {0};

static void TerminalRenderCharacter(FrameBufferType *FrameBuffer,
                                    TerminalType *Terminal, uint32_t X,
                                    uint32_t Y) {
  int Character = (uint8_t)TerminalScreen[Y][X];

  uint32_t PixelX = X * Terminal->FontWidth;
  uint32_t PixelY = Y * Terminal->FontHeight;

  for (uint32_t Sy = 0; Sy < Terminal->FontHeight; Sy++) {
    for (uint32_t Sx = 0; Sx < Terminal->FontWidth; Sx++) {
      uint32_t Fx = Sx * 8 / Terminal->FontWidth;
      uint32_t Fy = Sy * 8 / Terminal->FontHeight;

      bool Bit = Font[Character][Fy] & (1 << Fx);

      PutPixel(FrameBuffer, PixelX + Sx, PixelY + Sy,
               Bit ? TerminalForeground : TerminalBackground);
    }
  }
}

void InitializeTerminal(FrameBufferType *FrameBuffer, TerminalType *Terminal) {
  Terminal->Width = 80;
  Terminal->Height = 60;

  Terminal->FontWidth = FrameBuffer->Width / Terminal->Width;
  Terminal->FontHeight = FrameBuffer->Height / Terminal->Height;

  Terminal->Screen = (char *)TerminalScreen;
  Terminal->ScreenSize = sizeof(TerminalScreen);

  Terminal->CursorX = 0;
  Terminal->CursorY = 0;

  memset(TerminalScreen, ' ', sizeof(TerminalScreen));

  TerminalRender(FrameBuffer, Terminal);
}

void TerminalRender(FrameBufferType *FrameBuffer, TerminalType *Terminal) {
  if (!FrameBuffer || !FrameBuffer->FrameBuffer) {
    return;
  }

  for (uint32_t Y = 0; Y < Terminal->Height; Y++) {
    for (uint32_t X = 0; X < Terminal->Width; X++) {
      TerminalRenderCharacter(FrameBuffer, Terminal, X, Y);
    }
  }
}

static void TerminalScroll(FrameBufferType *FrameBuffer,
                           TerminalType *Terminal) {
  for (uint32_t Y = 1; Y < Terminal->Height; Y++) {
    memcpy(&TerminalScreen[Y - 1][0], &TerminalScreen[Y][0], Terminal->Width);
  }

  memset(&TerminalScreen[Terminal->Height - 1][0], ' ', Terminal->Width);

  Terminal->CursorY = Terminal->Height - 1;

  TerminalRender(FrameBuffer, Terminal);
}

void TerminalPutChar(FrameBufferType *FrameBuffer, TerminalType *Terminal,
                     int Character) {
  if (!FrameBuffer || !FrameBuffer->FrameBuffer) {
    return;
  }

  if (Character == '\n') {
    Terminal->CursorX = 0;
    Terminal->CursorY++;
  } else if (Character == '\r') {
    Terminal->CursorX = 0;
  } else if (Character == '\b') {
    if (Terminal->CursorX > 0) {
      Terminal->CursorX--;

      TerminalScreen[Terminal->CursorY][Terminal->CursorX] = ' ';

      TerminalRenderCharacter(FrameBuffer, Terminal, Terminal->CursorX,
                              Terminal->CursorY);
    }
  } else {
    if (Character < 32 || Character >= 128) {
      return;
    }

    TerminalScreen[Terminal->CursorY][Terminal->CursorX] = (char)Character;

    TerminalRenderCharacter(FrameBuffer, Terminal, Terminal->CursorX,
                            Terminal->CursorY);

    Terminal->CursorX++;

    if (Terminal->CursorX >= Terminal->Width) {
      Terminal->CursorX = 0;
      Terminal->CursorY++;
    }
  }

  if (Terminal->CursorY >= Terminal->Height) {
    TerminalScroll(FrameBuffer, Terminal);
  }
}
