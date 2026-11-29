#pragma once
#include <stdint.h>

#define QemuCfgBase 0x09020000
#define QemuCfgData (QemuCfgBase + 0x00)
#define QemuCfgSelector (QemuCfgBase + 0x08)
#define QemuCfgDmaAddr (QemuCfgBase + 0x10)

#define QemuCfgDmaCtlError 0x01
#define QemuCfgDmaCtlRead 0x02
#define QemuCfgDmaCtlSkip 0x04
#define QemuCfgDmaCtlSelect 0x08
#define QemuCfgDmaCtlWrite 0x10

#define QemuCfgFileDirectory 0x19

typedef struct __attribute__((packed)) {
  uint32_t Control;
  uint32_t Length;
  uint64_t Address;
} FwCfgDmaDescriptor;

typedef struct __attribute__((packed)) {
  uint32_t Size;
  uint16_t Select;
  uint16_t Reserved;
  uint8_t Name[56];
} FwCfgFile;

void QemuDmaTransfer(uint32_t Control, uint32_t Length, uint64_t Address);
