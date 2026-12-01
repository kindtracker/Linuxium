.syntax unified
.arm

.section .text
.align 2

.extern kPanic

.macro CaptureContext Name, PcOffset, Message

.global \Name
.type \Name, %function

\Name:
    sub sp, sp, #72
    stmia sp, {r0-r12}

    add r1, sp, #72
    str r1, [sp, #52]
    str lr, [sp, #56]

    sub r1, lr, #\PcOffset
    str r1, [sp, #60]

    mrs r1, cpsr
    str r1, [sp, #64]

    mrs r1, spsr
    str r1, [sp, #68]

    cpsid if

    mov r0, sp
    ldr r1, =\Message
    bl kPanic

1:
    wfi
    b 1b

.size \Name, . - \Name
.endm

CaptureContext CaptureUndefinedContext,     4, UndefinedMessage
CaptureContext CapturePrefetchAbortContext, 4, PrefetchAbortMessage
CaptureContext CaptureDataAbortContext,     8, DataAbortMessage
CaptureContext CaptureIrqContext,           4, IrqMessage
CaptureContext CaptureFiqContext,           4, FiqMessage
CaptureContext CaptureSvcContext,           4, SvcMessage

.global CaptureCurrent
.type CaptureCurrent, %function

CaptureCurrent:
    sub sp, sp, #72
    stmia sp, {r0-r12}

    add r1, sp, #72
    str r1, [sp, #52]
    str lr, [sp, #56]

    mov r1, lr
    str r1, [sp, #60]

    mrs r1, cpsr
    str r1, [sp, #64]

    mov r1, #0
    str r1, [sp, #68]

    mov r0, sp
    add sp, sp, #72
    bx lr

.size CaptureCurrent, . - CaptureCurrent

.section .rodata
.align 2

UndefinedMessage:
    .asciz "Undefined Instruction"

PrefetchAbortMessage:
    .asciz "Prefetch Abort"

DataAbortMessage:
    .asciz "Data Abort"

IrqMessage:
    .asciz "IRQ Exception"

FiqMessage:
    .asciz "FIQ Exception"

SvcMessage:
    .asciz "Supervisor Call"

CurrentMessage:
    .asciz "Current Context"
