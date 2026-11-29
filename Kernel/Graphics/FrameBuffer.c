#include <Kernel/Graphics/FrameBuffer.h>

void PutPixel(FrameBufferType *FrameBuffer, uint32_t X, uint32_t Y,
              uint32_t Color) {
  if (X >= FrameBuffer->Width || Y >= FrameBuffer->Height) {
    return;
  }

  uint8_t *FrameBufferAddress = FrameBuffer->FrameBuffer;
  uint32_t Offset = (Y * FrameBuffer->Width + X) * 3;

  FrameBufferAddress[Offset + 0] = (Color >> 16) & 0xFF;
  FrameBufferAddress[Offset + 1] = (Color >> 8) & 0xFF;
  FrameBufferAddress[Offset + 2] = Color & 0xFF;
}
