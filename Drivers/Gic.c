#include "Gic.h"
#include <Drivers/Helper.h>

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
  return ((GicDistRead(GicDistTyper) >> 5) & 0x7) + 1;
}

static inline unsigned int GicMaxInterrupt(void) {
  unsigned int Lines = (GicDistRead(GicDistTyper) & 0x1f) + 1;
  unsigned int Count = Lines * 32;

  if (Count > 1020) {
    Count = 1020;
  }

  return Count;
}

static int GicConfigureInterrupt(unsigned int Vector,
                                 enum InterruptTriggerMode TriggerMode,
                                 enum InterruptPolarity Polarity) {
  if (Vector < GicBaseSpi || Vector >= GicMaxInterrupt()) {
    return LinuxiumFail;
  }

  if (Polarity != InterruptPolarityHigh) {
    return LinuxiumFail;
  }

  unsigned int RegisterIndex = Vector / 16;
  unsigned int BitShift = ((Vector % 16) * 2) + 1;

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
  uint32_t Iidr = GicDistRead(GicDistIidr);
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

  for (unsigned int Index = 0; Index < (MaxInterrupt + 3) / 4; Index++) {
    GicDistWrite(GicDistIpriorityr(Index), 0xa0a0a0a0);
  }

  GicDistWrite(GicDistCtlr, 2);

  GicCpuWrite(GicCpuPmr, 0xff);
  GicCpuWrite(GicCpuBpr, 0);
  GicCpuWrite(GicCpuCtlr, 2);

  return LinuxiumOk;
}

int InitializeGicCpu(void) {
  GicCpuWrite(GicCpuCtlr, 1);
  GicCpuWrite(GicCpuPmr, 0xFF);
  return LinuxiumOk;
}

int GicRegisterHandler(unsigned int Vector, GicIrqHandler Handler,
                       void *Argument) {
  return LinuxiumOk;
}

int GicEnableInterrupt(uint32_t Number) {
  if (Number >= GicMaxInterrupt()) {
    return LinuxiumFail;
  }

  uint32_t Register = GicDistIsenabler(Number / 32);
  uint32_t Bit = 1U << (Number % 32);

  GicDistWrite(Register, Bit);

  return LinuxiumOk;
}

int GicDisableInterrupt(uint32_t Number) {
  if (Number >= GicMaxInterrupt()) {
    return LinuxiumFail;
  }

  uint32_t Register = GicDistIcenabler(Number / 32);
  uint32_t Bit = 1U << (Number % 32);

  GicDistWrite(Register, Bit);

  return LinuxiumOk;
}

int GicAcknowledgeInterrupt(void) { return LinuxiumOk; }

void GicEndInterrupt(unsigned int Vector) {}
