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

size_t InitializeRamFb(void);
