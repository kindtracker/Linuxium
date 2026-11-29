#pragma once
#include <stdint.h>

void ExceptionUndefined(void);
void ExceptionPrefetchAbort(void);
void ExceptionDataAbort(void);
void ExceptionReserved(void);
void ExceptionIrq(void);
void ExceptionFiq(void);
uint32_t ExceptionSvc(uint32_t *Instruction);

void InitializeInterrupts(void);
