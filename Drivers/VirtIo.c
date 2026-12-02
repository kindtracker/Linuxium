#include <Drivers/VirtIo.h>
#include <Include/Linuxium.h>

#include <stdint.h>
#include <stdio.h>

VirtIoDevice *VirtIoDevices[32] = {0};
int VirtIoDeviceCount = 0;

static VirtIoDescriptor Descriptors[VirtIoQueueSize]
    __attribute__((aligned(16)));

static VirtIoAvailable Available __attribute__((aligned(2)));

static VirtIoUsed Used __attribute__((aligned(4)));

static VirtIoInputEvent Events[VirtIoQueueSize] __attribute__((aligned(4)));

static uint16_t LastUsedIndex = 0;

const char *VirtIoDeviceToString(uint32_t DeviceId) {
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
    return "Unknown";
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

static int VirtIoInitializeDevice(volatile VirtIoDevice *Device) {
  printf("[VirtIo] Initializing device at %p\n", (void *)Device);

  if (!Device) {
    puts("[VirtIo] Error: Null device\n");
    return LinuxiumFail;
  }

  printf("[VirtIo] Magic: 0x%08X\n", Device->MagicValue);
  printf("[VirtIo] Version: %u\n", Device->Version);
  printf("[VirtIo] Device ID: %u\n", Device->DeviceId);
  printf("[VirtIo] Vendor ID: 0x%08X\n", Device->VendorId);
  printf("[VirtIo] Initial status: 0x%02X\n", Device->Status);

  if (Device->MagicValue != VirtIoMagicValue) {
    puts("[VirtIo] Error: Invalid magic value\n");
    return LinuxiumFail;
  }

  puts("[VirtIo] Resetting device\n");

  Device->Status = 0;

  uint32_t Timeout = 1000000;

  while (Device->Status != 0 && Timeout--) {
  }

  if (Device->Status != 0) {
    puts("[VirtIo] Error: Device reset timed out\n");
    return LinuxiumFail;
  }

  puts("[VirtIo] Device reset successful\n");

  Device->Status = VirtIoStatusAcknowledge;
  printf("[VirtIo] Status after ACKNOWLEDGE: 0x%02X\n", Device->Status);

  Device->Status |= VirtIoStatusDriver;
  printf("[VirtIo] Status after DRIVER: 0x%02X\n", Device->Status);

  if (Device->Version != 1) {
    printf("[VirtIo] Error: Expected MMIO version 2, got %u\n",
           Device->Version);
    Device->Status |= VirtIoStatusFailed;
    return LinuxiumFail;
  }

  puts("[VirtIo] Reading device features\n");

  Device->DeviceFeatureSelect = 0;
  uint32_t FeaturesLow = Device->DeviceFeatures;

  Device->DeviceFeatureSelect = 1;
  uint32_t FeaturesHigh = Device->DeviceFeatures;

  printf("[VirtIo] Features low:  0x%08X\n", FeaturesLow);
  printf("[VirtIo] Features high: 0x%08X\n", FeaturesHigh);

  if (!(FeaturesHigh & VirtIoFeatureVersion1)) {
    puts("[VirtIo] Error: VERSION_1 not supported\n");
    Device->Status |= VirtIoStatusFailed;
    return LinuxiumFail;
  }

  puts("[VirtIo] VERSION_1 supported\n");

  Device->DriverFeatureSelect = 0;
  Device->DriverFeatures = 0;

  printf("[VirtIo] Driver features low: 0x%08X\n", Device->DriverFeatures);

  Device->DriverFeatureSelect = 1;
  Device->DriverFeatures = VirtIoFeatureVersion1;

  printf("[VirtIo] Driver features high: 0x%08X\n", Device->DriverFeatures);

  Device->Status |= VirtIoStatusFeaturesOk;

  printf("[VirtIo] Status after FEATURES_OK: 0x%02X\n", Device->Status);

  if (!(Device->Status & VirtIoStatusFeaturesOk)) {
    puts("[VirtIo] Error: FEATURES_OK rejected\n");
    Device->Status |= VirtIoStatusFailed;
    return LinuxiumFail;
  }

  puts("[VirtIo] Generic initialization successful\n");

  return LinuxiumOk;
}

static int VirtIoInitializeQueue(volatile VirtIoDevice *Device) {
  puts("[VirtIo] Initializing input queue\n");

  Device->QueueSelect = 0;

  printf("[VirtIo] Queue select: %u\n", Device->QueueSelect);

  uint32_t QueueMaximum = Device->QueueNumberMaximum;

  printf("[VirtIo] Queue maximum: %u\n", QueueMaximum);
  printf("[VirtIo] Requested queue size: %u\n", VirtIoQueueSize);

  if (QueueMaximum == 0) {
    puts("[VirtIo] Error: Queue is not available\n");
    return LinuxiumFail;
  }

  if (QueueMaximum < VirtIoQueueSize) {
    printf("[VirtIo] Error: Queue maximum too small (%u)\n", QueueMaximum);
    return LinuxiumFail;
  }

  Device->QueueNumber = VirtIoQueueSize;

  printf("[VirtIo] Queue size configured: %u\n", Device->QueueNumber);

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

  printf("[VirtIo] Descriptor address: %p\n", (void *)Descriptors);
  printf("[VirtIo] Available address:  %p\n", (void *)&Available);
  printf("[VirtIo] Used address:       %p\n", (void *)&Used);
  printf("[VirtIo] Events address:     %p\n", (void *)Events);

  Device->QueueDescriptorLow = (uint32_t)(uintptr_t)Descriptors;
  Device->QueueDescriptorHigh = 0;

  Device->QueueDriverLow = (uint32_t)(uintptr_t)&Available;
  Device->QueueDriverHigh = 0;

  Device->QueueDeviceLow = (uint32_t)(uintptr_t)&Used;
  Device->QueueDeviceHigh = 0;

  printf("[VirtIo] Descriptor physical address: 0x%08X\n",
         Device->QueueDescriptorLow);
  printf("[VirtIo] Driver physical address: 0x%08X\n", Device->QueueDriverLow);
  printf("[VirtIo] Device physical address: 0x%08X\n", Device->QueueDeviceLow);

  __asm__ volatile("dmb sy" ::: "memory");

  Device->QueueReady = 1;

  printf("[VirtIo] Queue ready: %u\n", Device->QueueReady);

  if (Device->QueueReady != 1) {
    puts("[VirtIo] Error: QueueReady was rejected\n");
    return LinuxiumFail;
  }

  puts("[VirtIo] Queue initialization successful\n");

  return LinuxiumOk;
}

static int VirtIoInitializeInput(volatile VirtIoDevice *Device) {
  puts("[VirtIo] Initializing input device\n");

  int Status = VirtIoInitializeQueue(Device);

  if (Status != LinuxiumOk) {
    puts("[VirtIo] Error: Queue initialization failed\n");
    return LinuxiumFail;
  }

  Device->Status |= VirtIoStatusDriverOk;

  printf("[VirtIo] Final status: 0x%02X\n", Device->Status);

  if (!(Device->Status & VirtIoStatusDriverOk)) {
    puts("[VirtIo] Error: DRIVER_OK was not accepted\n");
    return LinuxiumFail;
  }

  puts("[VirtIo] Input device initialization successful\n");

  return LinuxiumOk;
}

void VirtIoInputPoll(VirtIoDevice *Device) {
  while (LastUsedIndex != Used.Index) {
    __asm__ volatile("dmb sy" ::: "memory");

    uint32_t RingIndex = LastUsedIndex % VirtIoQueueSize;
    uint32_t Id = Used.Ring[RingIndex].Id;

    if (Id >= VirtIoQueueSize) {
      printf("[VirtIo] Error: Invalid descriptor ID: %u\n", Id);
      return;
    }

    volatile VirtIoInputEvent *Event = &Events[Id];

    uint16_t Type = Event->Type;
    uint16_t Code = Event->Code;
    uint32_t Value = Event->Value;

    printf("[VirtIo] Input event: type=%u code=%u value=%u\n", Type, Code,
           Value);

    Available.Ring[Available.Index % VirtIoQueueSize] = Id;

    __asm__ volatile("dmb sy" ::: "memory");

    Available.Index++;
    LastUsedIndex++;

    Device->QueueNotify = 0;
  }
}

void InitializeVirtIo(void) {
  puts("\n[VirtIo] Starting device discovery\n");

  VirtIoDeviceCount = 0;

  for (int Idx = 0; Idx < VirtIoMmioCount; Idx++) {
    uintptr_t Address =
        (uintptr_t)VirtIoMmioBase + (uintptr_t)Idx * VirtIoMmioSize;

    volatile VirtIoDevice *Device = (volatile VirtIoDevice *)Address;

    printf("[VirtIo] Scanning slot %d at 0x%08X\n", Idx, (uint32_t)Address);

    uint32_t Magic = Device->MagicValue;

    if (Magic != VirtIoMagicValue) {
      printf("[VirtIo] No device (magic=0x%08X)\n", Magic);
      continue;
    }

    printf("[VirtIo] Found device ID=%u version=%u\n", Device->DeviceId,
           Device->Version);

    if (Device->DeviceId == 0) {
      puts("[VirtIo] Empty device slot\n");
      continue;
    }

    if (VirtIoDeviceCount >= 32) {
      puts("[VirtIo] Error: Device array full\n");
      break;
    }

    VirtIoDevices[VirtIoDeviceCount++] = (VirtIoDevice *)Device;
  }

  printf("\n[VirtIo] Found %d device(s)\n\n", VirtIoDeviceCount);

  for (int Idx = 0; Idx < VirtIoDeviceCount; Idx++) {
    volatile VirtIoDevice *Device = (volatile VirtIoDevice *)VirtIoDevices[Idx];

    const char *Name = VirtIoDeviceToString(Device->DeviceId);

    printf("[VirtIo] Device %d: %s\n", Idx, Name);

    int Status = VirtIoInitializeDevice(Device);

    if (Status != LinuxiumOk) {
      printf("[VirtIo] Error: Generic initialization failed for %s\n", Name);
      continue;
    }

    if (Device->DeviceId != 18) {
      printf("[VirtIo] No driver implemented for %s\n", Name);
      continue;
    }

    Status = VirtIoInitializeInput(Device);

    if (Status != LinuxiumOk) {
      printf("[VirtIo] Error: Input initialization failed\n");
      continue;
    }

    printf("[VirtIo] %s initialized successfully\n", Name);
  }

  puts("\n[VirtIo] Discovery finished\n");
}
