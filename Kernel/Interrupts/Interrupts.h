#pragma once
#include <stdint.h>

void ExceptionUndefined(void);
void ExceptionPrefetchAbort(void);
void ExceptionDataAbort(uint32_t *ExceptionFrame);
void ExceptionReserved(void);
void ExceptionIrq(void);
void ExceptionFiq(void);
uint32_t ExceptionSvc(uint32_t *Instruction);

void InitializeInterrupts(void);
