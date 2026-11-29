ENTRY(_Start)

SECTIONS
{
  . = 0x40010000;

  .text :
  {
    KEEP(*(.text.boot))
    *(.text*)
  }

  .rodata :
  {
    *(.rodata*)
  }

  .data :
  {
    *(.data*)
  }

  .bss :
  {
    _BssStart = .;
    *(.bss*)
    *(COMMON)
    _BssEnd = .;
  }

  . = ALIGN(16);
  . += 0x4000;
  _StackTop = .;
}
