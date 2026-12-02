#pragma once
#include <stdint.h>

#define VirtIoMmioBase 0x0A000000
#define VirtIoMmioSize 0x200
#define VirtIoMmioCount 32
#define VirtIoMagicValue 0x74726976

#define VirtIoQueueSize 8

#define VirtIoFeatureVersion1 (1U << 0)
#define VirtIoStatusAcknowledge 1
#define VirtIoStatusDriver 2
#define VirtIoStatusDriverOk 4
#define VirtIoStatusFeaturesOk 8
#define VirtIoStatusFailed 128

typedef struct __attribute__((packed)) {
  uint32_t MagicValue;
  uint32_t Version;
  uint32_t DeviceId;
  uint32_t VendorId;
  uint32_t Features;
  uint32_t FeatureSelect;
  uint32_t DeviceFeatures;
  uint32_t DeviceFeatureSelect;
  uint32_t DriverFeatures;
  uint32_t DriverFeatureSelect;
  uint32_t QueueSelect;
  uint32_t QueueNumberSelect;
  uint32_t QueueNumberMaximum;
  uint32_t QueueNumber;
  uint32_t QueueReady;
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
  uint32_t QueueDeviceLow;
  uint32_t QueueDeviceHigh;
  uint32_t SharedMemoryIdSelect;
  uint32_t SharedMemoryLengthLow;
  uint32_t SharedMemoryLengthHigh;
  uint32_t SharedMemoryBaseLow;
  uint32_t SharedMemoryBaseHigh;
  uint32_t QueueReset;
  uint32_t ConfigGeneration;
} VirtIoDevice;

typedef struct __attribute__((packed)) {
  uint64_t Address;
  uint32_t Length;
  uint16_t Flags;
  uint16_t Next;
} VirtIoDescriptor;

typedef struct __attribute__((packed)) {
  uint16_t Flags;
  uint16_t Index;
  uint16_t Ring[8];
} VirtIoAvailable;

typedef struct __attribute__((packed)) {
  uint32_t Id;
  uint32_t Length;
} VirtIoUsedElement;

typedef struct __attribute__((packed)) {
  uint16_t Flags;
  uint16_t Index;
  VirtIoUsedElement Ring[8];
} VirtIoUsed;

typedef struct __attribute__((packed)) {
  uint16_t Type;
  uint16_t Code;
  uint32_t Value;
} VirtIoInputEvent;

extern VirtIoDevice *VirtIoDevices[32];
extern int VirtIoDeviceCount;

const char *VirtIoDeviceToString(uint32_t DeviceId);
void VirtIoInputPoll(VirtIoDevice *Device);

void InitializeVirtIo(void);
