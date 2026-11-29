#pragma once
#include <stdint.h>

typedef struct __attribute__((packed)) {
  uint64_t Address;
  uint32_t FourCC;
  uint32_t Flags;
  uint32_t Width;
  uint32_t Height;
  uint32_t Stride;
} RamFbCfg;

void InitializeRamFb(uint32_t FrameBuffer, uint32_t Width, uint32_t Height);
