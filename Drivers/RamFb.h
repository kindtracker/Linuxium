#pragma once
#include <stdint.h>

struct __attribute__((packed)) RamFbCfg {
  uint64_t Address;
  uint32_t PixelFormat;
  uint32_t Flags;
  uint32_t Width;
  uint32_t Height;
  uint32_t Stride;
};

void InitializeRamFb(uint32_t FrameBuffer, uint32_t Width, uint32_t Height);
