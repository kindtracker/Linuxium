#include <Drivers/Gic.h>
#include <Drivers/Helper.h>

#include <stddef.h>
#include <stdint.h>

#define GicDistBase 0x08000000
#define GicCpuBase 0x08010000

#define GicCpuCtlr 0x0000
#define GicCpuPmr 0x0004
#define GicCpuBpr 0x0008
#define GicCpuIar 0x000c
#define GicCpuEoir 0x0010
#define GicCpuRpr 0x0014
#define GicCpuHppir 0x0018
#define GicCpuAbpr 0x001c
#define GicCpuAiar 0x0020
#define GicCpuAeoir 0x0024
#define GicCpuAhppir 0x0028
#define GicCpuApr(Index) (0x00d0 + (Index) * 4)
#define GicCpuNsapr(Index) (0x00e0 + (Index) * 4)
#define GicCpuIidr 0x00fc

#define GicDistCtlr 0x0000
#define GicDistTyper 0x0004
#define GicDistIidr 0x0008

#define GicDistIgroupr(Index) (0x0080 + (Index) * 4)
#define GicDistIsenabler(Index) (0x0100 + (Index) * 4)
#define GicDistIcenabler(Index) (0x0180 + (Index) * 4)
#define GicDistIspendr(Index) (0x0200 + (Index) * 4)
#define GicDistIcpendr(Index) (0x0280 + (Index) * 4)
#define GicDistIsactiver(Index) (0x0300 + (Index) * 4)
#define GicDistIcactiver(Index) (0x0380 + (Index) * 4)
#define GicDistIpriorityr(Index) (0x0400 + (Index) * 4)
#define GicDistItargetsr(Index) (0x0800 + (Index) * 4)
#define GicDistIcfgr(Index) (0x0c00 + (Index) * 4)

#define GicBaseSgi 0
#define GicBasePpi 16
#define GicBaseSpi 32

#define GicMaxCpuCount 8
#define GicMaxInterruptCount 1020
#define GicMaxPerCpuInterrupt 32

typedef struct GicInterruptHandler {
  GicIrqHandler IrqHandler;
  void *Argument;
} GicInterruptHandler;

static GicInterruptHandler InterruptHandlerTablePerCpu[GicMaxPerCpuInterrupt]
                                                      [GicMaxCpuCount];

static GicInterruptHandler
    InterruptHandlerTableShared[GicMaxInterruptCount - GicMaxPerCpuInterrupt];

static inline uint32_t GicDistRead(uint32_t Register) {
  volatile uint32_t *Pointer =
      (volatile uint32_t *)(uintptr_t)(GicDistBase + Register);

  return MmioRead32(Pointer);
}

static inline void GicDistWrite(uint32_t Register, uint32_t Value) {
  volatile uint32_t *Pointer =
      (volatile uint32_t *)(uintptr_t)(GicDistBase + Register);

  MmioWrite32(Pointer, Value);
}

static inline uint32_t GicCpuRead(uint32_t Register) {
  volatile uint32_t *Pointer =
      (volatile uint32_t *)(uintptr_t)(GicCpuBase + Register);

  return MmioRead32(Pointer);
}

static inline void GicCpuWrite(uint32_t Register, uint32_t Value) {
  volatile uint32_t *Pointer =
      (volatile uint32_t *)(uintptr_t)(GicCpuBase + Register);

  MmioWrite32(Pointer, Value);
}

static inline unsigned int GicMaxCpu(void) {
  unsigned int Count = ((GicDistRead(GicDistTyper) >> 5) & 0x7) + 1;

  if (Count > GicMaxCpuCount) {
    Count = GicMaxCpuCount;
  }

  return Count;
}

static inline unsigned int GicMaxInterrupt(void) {
  unsigned int Lines = (GicDistRead(GicDistTyper) & 0x1f) + 1;

  unsigned int Count = Lines * 32;

  if (Count > GicMaxInterruptCount) {
    Count = GicMaxInterruptCount;
  }

  return Count;
}

GicInterruptHandler *GicGetInterruptHandler(uint32_t Cpu, uint32_t Number) {
  if (Number >= GicMaxInterrupt()) {
    return NULL;
  }

  if (Number < GicMaxPerCpuInterrupt) {
    if (Cpu >= GicMaxCpu()) {
      return NULL;
    }

    return &InterruptHandlerTablePerCpu[Number][Cpu];
  }

  return &InterruptHandlerTableShared[Number - GicMaxPerCpuInterrupt];
}

static int GicConfigureInterrupt(unsigned int Number,
                                 enum InterruptTriggerMode TriggerMode,
                                 enum InterruptPolarity Polarity) {
  if (Number < GicBaseSpi || Number >= GicMaxInterrupt()) {
    return LinuxiumFail;
  }

  if (Polarity != InterruptPolarityHigh) {
    return LinuxiumFail;
  }

  if (TriggerMode != InterruptTriggerEdge &&
      TriggerMode != InterruptTriggerLevel) {
    return LinuxiumFail;
  }

  unsigned int RegisterIndex = Number / 16;
  unsigned int BitShift = ((Number % 16) * 2) + 1;

  uint32_t Value = GicDistRead(GicDistIcfgr(RegisterIndex));

  if (TriggerMode == InterruptTriggerEdge) {
    Value |= (1U << BitShift);
  } else {
    Value &= ~(1U << BitShift);
  }

  GicDistWrite(GicDistIcfgr(RegisterIndex), Value);

  return LinuxiumOk;
}

int InitializeGic(void) {
  uint32_t Iidr = GicCpuRead(GicCpuIidr);
  unsigned int Version = (Iidr >> 16) & 0xf;

  if (Version != 2) {
    return LinuxiumFail;
  }

  unsigned int MaxInterrupt = GicMaxInterrupt();

  GicDistWrite(GicDistCtlr, 0);

  for (unsigned int Index = 0; Index < (MaxInterrupt + 31) / 32; Index++) {
    GicDistWrite(GicDistIcenabler(Index), 0xffffffff);
    GicDistWrite(GicDistIcpendr(Index), 0xffffffff);
  }

  for (unsigned int Index = 32; Index < MaxInterrupt; Index += 4) {
    GicDistWrite(GicDistItargetsr(Index / 4), 0x01010101);
  }

  for (unsigned int Index = 32; Index < MaxInterrupt; Index++) {
    GicConfigureInterrupt(Index, InterruptTriggerEdge, InterruptPolarityHigh);
  }

  for (unsigned int Index = 8; Index < (MaxInterrupt + 3) / 4; Index++) {
    GicDistWrite(GicDistIpriorityr(Index), 0xa0a0a0a0);
  }

  GicDistWrite(GicDistCtlr, 1);

  return LinuxiumOk;
}

int InitializeGicCpu(void) {
  GicDistWrite(GicDistIcenabler(0), 0xffffffff);
  GicDistWrite(GicDistIcpendr(0), 0xffffffff);

  for (unsigned int Index = 0; Index < 8; Index++) {
    GicDistWrite(GicDistIpriorityr(Index), 0xa0a0a0a0);
  }

  GicCpuWrite(GicCpuPmr, 0xff);
  GicCpuWrite(GicCpuBpr, 0);
  GicCpuWrite(GicCpuCtlr, 1);

  return LinuxiumOk;
}

int GicRegisterHandler(uint32_t Cpu, uint32_t Number, GicIrqHandler IrqHandler,
                       void *Argument) {
  if (IrqHandler == NULL) {
    return LinuxiumFail;
  }

  GicInterruptHandler *Handler = GicGetInterruptHandler(Cpu, Number);

  if (Handler == NULL) {
    return LinuxiumFail;
  }

  Handler->IrqHandler = IrqHandler;
  Handler->Argument = Argument;

  return LinuxiumOk;
}

int GicEnableInterrupt(uint32_t Number) {
  if (Number < 16 || Number >= GicMaxInterrupt()) {
    return LinuxiumFail;
  }

  uint32_t Register = GicDistIsenabler(Number / 32);
  uint32_t Bit = 1U << (Number % 32);

  GicDistWrite(Register, Bit);

  return LinuxiumOk;
}

int GicDisableInterrupt(uint32_t Number) {
  if (Number < 16 || Number >= GicMaxInterrupt()) {
    return LinuxiumFail;
  }

  uint32_t Register = GicDistIcenabler(Number / 32);
  uint32_t Bit = 1U << (Number % 32);

  GicDistWrite(Register, Bit);

  return LinuxiumOk;
}

uint32_t GicAcknowledgeInterrupt(void) { return GicCpuRead(GicCpuIar); }

void GicEndInterrupt(uint32_t AcknowledgeValue) {
  GicCpuWrite(GicCpuEoir, AcknowledgeValue);
}
