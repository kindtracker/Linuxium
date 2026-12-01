.syntax unified
.arm

.global _Start
.global InitializeExceptionStacks

.extern LinuxiumStart

.extern _FiqStackTop
.extern _IrqStackTop
.extern _AbtStackTop
.extern _UndStackTop
.extern _SvcStackTop
.extern _SystemStackTop

.section .text.boot
.align 2

InitializeExceptionStacks:
  mov r4, lr
  cpsid if

  mov r0, #0xD1
  msr cpsr_c, r0
  ldr sp, =_FiqStackTop

  mov r0, #0xD2
  msr cpsr_c, r0
  ldr sp, =_IrqStackTop

  mov r0, #0xD7
  msr cpsr_c, r0
  ldr sp, =_AbtStackTop

  mov r0, #0xDB
  msr cpsr_c, r0
  ldr sp, =_UndStackTop

  mov r0, #0xD3
  msr cpsr_c, r0
  ldr sp, =_SvcStackTop

  mov r0, #0xDF
  msr cpsr_c, r0
  ldr sp, =_SystemStackTop

  bx r4

_Start:
  cpsid if

  mov r5, r2

  bl InitializeExceptionStacks
  mov r0, r5
  bl LinuxiumStart

1:
  b 1b

.size _Start, . - _Start
