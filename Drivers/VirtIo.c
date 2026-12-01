#include <Drivers/VirtIo.h>

#include <stdint.h>
#include <stdio.h>

VirtIoDevice *Devices[32] = {0};
int DeviceCount = 0;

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
  }
}
