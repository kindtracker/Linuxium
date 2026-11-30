#pragma once
#include <stdint.h>

enum {
  IrqSoftware0 = 0,
  IrqSoftware1,
  IrqSoftware2,
  IrqSoftware3,
  IrqSoftware4,
  IrqSoftware5,
  IrqSoftware6,
  IrqSoftware7,
  IrqSoftware8,
  IrqSoftware9,
  IrqSoftware10,
  IrqSoftware11,
  IrqSoftware12,
  IrqSoftware13,
  IrqSoftware14,
  IrqSoftware15,
  IrqVirtualMaintenance = 25,
  IrqHypervisorTimer = 26,
  IrqVirtualTimer = 27,
  IrqLegacyIrq = 28,
  IrqSecurePhysicalTimer = 29,
  IrqNonSecurePhysicalTimer = 30,
  IrqLegacyFiq = 31,
};

void ExceptionUndefined(void);
void ExceptionPrefetchAbort(void);
void ExceptionDataAbort(uint32_t *ExceptionFrame);
void ExceptionReserved(void);
void ExceptionIrq(void);
void ExceptionFiq(void);
uint32_t ExceptionSvc(uint32_t *Instruction);

void InitializeInterrupts(void);
