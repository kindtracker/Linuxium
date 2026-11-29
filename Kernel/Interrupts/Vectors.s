.section .text.boot
.align 5

.global ExceptionVectors
ExceptionVectors:
  b _Start
  b UndefinedHandler
  b SvcHandler
  b PrefetchAbortHandler
  b DataAbortHandler
  b ReservedHandler
  b IrqHandler
  b FiqHandler
