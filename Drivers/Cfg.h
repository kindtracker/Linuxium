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

typedef struct __attribute__((packed)) {
  uint32_t Control;
  uint32_t Length;
  uint64_t Address;
} FwCfgDmaDescriptor;

void QemuDmaTransfer(uint32_t Control, uint32_t Length, uint64_t Address);
