#include <stdint.h>

#include <Drivers/Cfg.h>
#include <Drivers/Helper.h>

static volatile FwCfgDmaDescriptor FwCfg __attribute__((aligned(16)));

void QemuDmaTransfer(uint32_t Control, uint32_t Length, uint64_t Address) {
  FwCfg.Control = ToBigEndian32(Control);
  FwCfg.Length = ToBigEndian32(Length);
  FwCfg.Address = ToBigEndian64(Address);

  MmioWrite64(QemuCfgDmaAddr, ToBigEndian64((uint64_t)(uintptr_t)&FwCfg));

  while (ToBigEndian32(FwCfg.Control) != 0) {
  }
}
