#pragma once
#include <stdint.h>

#define VirtIoMmioBase 0x0A000000
#define VirtIoMmioSize 0x200
#define VirtIoMmioCount 32
#define VirtIoMagicValue 0x74726976

typedef struct __attribute__((packed)) {
  uint32_t MagicValue;
  uint32_t Version;
  uint32_t DeviceId;
  uint32_t VendorId;
  uint32_t Features;
  uint32_t FeatureSelect;
  uint32_t DriverFeatures;
  uint32_t DriverFeatureSelect;
  uint32_t QueueSelect;
  uint32_t QueueNumberSelect;
  uint32_t QueueNumberMaximum;
  uint32_t QueueNumber;
  uint32_t QueueNotify;
  uint32_t Reserved[2];
  uint32_t QueueNotifyOffset;
  uint32_t InterruptStatus;
  uint32_t InterruptAcknowledge;
  uint32_t Status;
  uint32_t QueueDescriptorLow;
  uint32_t QueueDescriptorHigh;
  uint32_t QueueDriverLow;
  uint32_t QueueDriverHigh;
  uint32_t SharedMemoryIdSelect;
  uint32_t SharedMemoryLengthLow;
  uint32_t SharedMemoryLengthHigh;
  uint32_t SharedMemoryBaseLow;
  uint32_t SharedMemoryBaseHigh;
  uint32_t QueueReset;
  uint32_t ConfigGeneration;
} VirtIoDevice;

void InitializeVirtIo(void);
