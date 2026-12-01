#include "VirtIo.h"
#include <Drivers/VirtIo.h>
#include <Include/Linuxium.h>

#include <stdint.h>
#include <stdio.h>

static VirtIoDevice *Devices[32] = {0};
static int DeviceCount = 0;

static VirtIoDescriptor Descriptors[VirtIoQueueSize]
    __attribute__((aligned(16)));

static VirtIoAvailable Available __attribute__((aligned(2)));

static VirtIoUsed Used __attribute__((aligned(4)));

static VirtIoInputEvent Events[VirtIoQueueSize] __attribute__((aligned(4)));

static uint16_t LastUsedIndex = 0;

static const char *VirtIoDeviceToString(uint32_t DeviceId) {
  switch (DeviceId) {
  case 1:
    return "Network";
  case 2:
    return "Block";
  case 3:
    return "Console";
  case 4:
    return "Entropy";
  case 5:
    return "Memory Balloon";
  case 6:
    return "IoMemory";
  case 7:
    return "RpMsg";
  case 8:
    return "SCSI";
  case 9:
    return "9P Transport";
  case 10:
    return "Mac80211 WLAN";
  case 11:
    return "Rproc Serial";
  case 12:
    return "CAIF";
  case 13:
    return "Memory Balloon";
  case 16:
    return "Gpu";
  case 17:
    return "Timer";
  case 18:
    return "Input";
  case 19:
    return "Socket";
  case 20:
    return "Crypto";
  case 21:
    return "Signal Distribution";
  case 22:
    return "Pstore";
  case 23:
    return "IOMMU";
  case 24:
    return "Memory";
  case 25:
    return "Sound";
  case 26:
    return "Filesystem";
  case 27:
    return "PMEM";
  case 28:
    return "RPMB";
  case 29:
    return "MAC80211 HWSIM";
  case 30:
    return "Video Encoder";
  case 31:
    return "Video Decoder";
  case 32:
    return "SCMI";
  case 33:
    return "Nitro Secure Module";
  case 34:
    return "I2C Adapter";
  case 35:
    return "Watchdog";
  case 36:
    return "Can";
  case 37:
    return "DmaBuf";
  case 38:
    return "Parameter Server";
  case 39:
    return "Audio Policy";
  case 40:
    return "Bluetooth";
  case 41:
    return "GpIo";
  case 42:
    return "Rdma";
  case 43:
    return "Pmu";
  default:
    return "Unknown";
  }
}

static int VirtIoInitializeDevice(VirtIoDevice *Device) {
  if (!Device || Device->MagicValue != VirtIoMagicValue) {
    return LinuxiumFail;
  }

  Device->Status = 0;

  Device->Status |= VirtIoStatusAcknowledge;
  Device->Status |= VirtIoStatusDriver;

  if (Device->Version != 1) {
    Device->Status |= VirtIoStatusFailed;
    return LinuxiumFail;
  }

  Device->DriverFeatures = 0;
  Device->DriverFeatureSelect = 0;

  Device->DriverFeatures = 0;
  Device->DriverFeatureSelect = 1;

  Device->Status |= VirtIoStatusFeaturesOk;

  return LinuxiumOk;
}

static int VirtIoInitializeQueue(VirtIoDevice *Device) {
  Device->QueueSelect = 0;

  Device->QueueNumber = VirtIoQueueSize;

  for (uint32_t Idx = 0; Idx < VirtIoQueueSize; Idx++) {
    Descriptors[Idx].Address = (uintptr_t)&Events[Idx];

    Descriptors[Idx].Length = sizeof(VirtIoInputEvent);
    Descriptors[Idx].Flags = 2;
    Descriptors[Idx].Next = 0;

    Available.Ring[Idx] = Idx;
  }

  Available.Flags = 0;
  Available.Index = VirtIoQueueSize;

  Used.Flags = 0;
  Used.Index = 0;

  LastUsedIndex = 0;

  Device->QueueDescriptorLow = (uint32_t)(uintptr_t)Descriptors;
  Device->QueueDescriptorHigh = 0;

  Device->QueueDriverLow = (uint32_t)(uintptr_t)&Available;
  Device->QueueDriverHigh = 0;

  Device->QueueDeviceLow = (uint32_t)(uintptr_t)&Used;
  Device->QueueDeviceHigh = 0;

  __asm__ volatile("dmb sy" ::: "memory");

  Device->QueueReady = 1;

  return LinuxiumOk;
}

static int VirtIoInitializeInput(VirtIoDevice *Device) {
  int Status = VirtIoInitializeQueue(Device);
  if (Status == LinuxiumFail) {
    return LinuxiumFail;
  }

  Device->Status |= VirtIoStatusDriverOk;

  return LinuxiumOk;
}

void VirtIoInputPoll(VirtIoDevice *Device) {
  while (LastUsedIndex != Used.Index) {
    __asm__ volatile("dmb sy" ::: "memory");

    uint32_t RingIndex = LastUsedIndex % VirtIoQueueSize;
    uint32_t Id = Used.Ring[RingIndex].Id;

    if (Id >= VirtIoQueueSize)
      return;

    volatile VirtIoInputEvent *Event = &Events[Id];

    uint16_t Type = Event->Type;
    uint16_t Code = Event->Code;
    uint32_t Value = Event->Value;

    if (Type == 1) {
      printf("Key event: code=%u value=%u\n", Code, Value);
    }

    Available.Ring[Available.Index % VirtIoQueueSize] = Id;
    __asm__ volatile("dmb sy" ::: "memory");
    Available.Index++;

    LastUsedIndex++;

    Device->QueueNotify = 0;
  }
}

void InitializeVirtIo(void) {
  for (int Idx = 0; Idx < VirtIoMmioCount; Idx++) {
    uint32_t Address = VirtIoMmioBase + Idx * VirtIoMmioSize;
    VirtIoDevice *Device = (VirtIoDevice *)Address;

    if (Device->MagicValue != VirtIoMagicValue) {
      continue;
    }

    if (Device->DeviceId == 0) {
      continue;
    }

    Devices[DeviceCount] = Device;
    DeviceCount++;
  }

  for (int Idx = 0; Idx < DeviceCount; Idx++) {
    VirtIoDevice *Device = Devices[Idx];
    const char *Name = VirtIoDeviceToString(Device->DeviceId);

    printf("Detected VirtIo %s device at slot %d\n", Name, Idx + 1);

    int Status = VirtIoInitializeDevice(Device);

    if (Status != LinuxiumOk) {
      puts("Device Initialization failed\n");
      continue;
    }

    Status = VirtIoInitializeInput(Device);

    if (Status == LinuxiumOk) {
      puts("Device initialized\n");
    } else {
      puts("Device Initialization failed\n");
    }
  }
}
