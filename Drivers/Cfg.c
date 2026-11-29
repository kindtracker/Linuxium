#include <stdbool.h>
#include <stdint.h>

#include <Drivers/Cfg.h>
#include <Drivers/Helper.h>
#include <Include/Linuxium.h>

static volatile FwCfgDmaDescriptor FwCfg __attribute__((aligned(16)));

bool QemuDmaTransfer(uint32_t Control, uint32_t Length, uint64_t Address) {
  FwCfg.Control = ToBigEndian32(Control);
  FwCfg.Length = ToBigEndian32(Length);
  FwCfg.Address = ToBigEndian64(Address);

  __asm__ volatile("dmb" ::: "memory");

  MmioWrite64(QemuCfgDmaAddr, ToBigEndian64((uint64_t)(uintptr_t)&FwCfg));

  for (uint32_t Timeout = 0; Timeout < 10000000; Timeout++) {
    uint32_t Status = ToBigEndian32(FwCfg.Control);

    if (Status == 0) {
      __asm__ volatile("dmb" ::: "memory");
      return LinuxiumOk;
    }

    if (Status & QemuCfgDmaCtlError) {
      return LinuxiumFail;
    }
  }

  return LinuxiumFail;
}
