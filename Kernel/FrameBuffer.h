#pragma once
#include <stdint.h>

#define _Color(R, G, B)                                                        \
  (((uint32_t)(B) << 16) | ((uint32_t)(G) << 8) | ((uint32_t)(R)))

typedef struct {
  uint8_t *FrameBuffer;
  uint32_t Width;
  uint32_t Height;
  uint32_t Bps;
} FrameBufferType;

void PutPixel(FrameBufferType *FrameBuffer, uint32_t X, uint32_t Y,
              uint32_t Color);
