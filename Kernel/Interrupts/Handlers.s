.section .text
.align 2

.extern ExceptionUndefined
.extern ExceptionPrefetchAbort
.extern ExceptionDataAbort
.extern ExceptionReserved
.extern ExceptionIrq
.extern ExceptionFiq
.extern ExceptionSvc

.global UndefinedHandler
.global PrefetchAbortHandler
.global DataAbortHandler
.global ReservedHandler
.global IrqHandler
.global FiqHandler
.global SvcHandler

UndefinedHandler:
  cpsid if
  bl ExceptionUndefined
1:
  b 1b

PrefetchAbortHandler:
  cpsid if
  bl ExceptionPrefetchAbort
2:
  b 2b

DataAbortHandler:
  sub lr, lr, #8
  srsdb sp!, #0x13
  cps #0x13
  push {r0-r3, r12, lr}
  bl ExceptionDataAbort
  pop {r0-r3, r12, lr}
  rfeia sp!

3:
  b 3b

ReservedHandler:
  cpsid if
  bl ExceptionReserved
4:
  b 4b

IrqHandler:
  cpsid if
  bl ExceptionIrq
5:
  b 5b

FiqHandler:
  cpsid if
  bl ExceptionFiq
6:
  b 6b

SvcHandler:
  push {r0-r3, r12, lr}

  mov r0, lr
  sub r0, r0, #4

  bl ExceptionSvc

  pop {r0-r3, r12, lr}
  movs pc, lr
