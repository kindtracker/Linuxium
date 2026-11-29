.global _Start

_Start:
    ldr sp, =_StackTop
    bl LinuxiumStart
1:
    b 1b

.size _Start, . - _Start
