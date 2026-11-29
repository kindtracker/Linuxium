#include <Drivers/Cfg.h>
#include <Drivers/Helper.h>
#include <Drivers/RamFb.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>

static FwCfgFile RamFbFile;
static RamFbCfg RamFbConfig;

void InitializeRamFb(uint32_t FrameBuffer, uint32_t Width, uint32_t Height) {
  uint32_t NumEntries = 0;

  puts("Getting entries...");

  QemuDmaTransfer((QemuCfgFileDirectory << 16) | QemuCfgDmaCtlSelect |
                      QemuCfgDmaCtlRead,
                  sizeof(uint32_t), (uint64_t)(uintptr_t)&NumEntries);

  NumEntries = ToBigEndian32(NumEntries);

  memset(&RamFbFile, 0, sizeof(RamFbFile));

  int Found = 0;

  puts("Reading file directory...");

  for (uint32_t Idx = 0; Idx < NumEntries; Idx++) {
    QemuDmaTransfer(QemuCfgDmaCtlRead, sizeof(FwCfgFile),
                    (uint64_t)(uintptr_t)&RamFbFile);

    if (strcmp((const char *)RamFbFile.Name, "etc/ramfb") == 0) {
      Found = 1;
      break;
    }
  }

  puts("Directory read successfully!");

  if (!Found) {
    return;
  }

  const uint32_t PixelFormat = ('R') | ('G' << 8) | ('2' << 16) | ('4' << 24);

  RamFbConfig.Address = ToBigEndian64((uint64_t)(uintptr_t)FrameBuffer);
  RamFbConfig.FourCC = ToBigEndian32(PixelFormat);
  RamFbConfig.Flags = ToBigEndian32(0);
  RamFbConfig.Width = ToBigEndian32(Width);
  RamFbConfig.Height = ToBigEndian32(Height);
  RamFbConfig.Stride = ToBigEndian32(Width * 3);

  puts("Loading frame buffer.");

  uint16_t Selector = ToBigEndian16(RamFbFile.Select);
  QemuDmaTransfer(((uint32_t)Selector << 16) | QemuCfgDmaCtlSelect |
                      QemuCfgDmaCtlWrite,
                  sizeof(RamFbConfig), (uint64_t)(uintptr_t)&RamFbConfig);
}
