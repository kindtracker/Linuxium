#pragma once
#include <Include/Linuxium.h>

typedef VoidVoidHanlder IrqHandler;

int IrqRegister(int Number, IrqHanlder Handler);
uint32_t IrqGetAcknowledgeValue(void);
int IrqEndInterrupt(uint32_t AcknowledgeValue);
