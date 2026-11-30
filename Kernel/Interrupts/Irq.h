#pragma once
#include <Include/Linuxium.h>

typedef VoidVoidHanlder IrqHandler;

int IrqRegister(int Number, IrqHanlder Handler);
