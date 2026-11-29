ENTRY(_Start)

MEMORY
{
    RAM (rwx) : ORIGIN = 0x40000000, LENGTH = 128M
}

SECTIONS
{
    . = 0x40010000;

    .text :
    {
        KEEP(*(.text.boot))
        *(.text*)
    } > RAM

    .rodata :
    {
        *(.rodata*)
    } > RAM

    .data :
    {
        *(.data*)
    } > RAM

    .bss :
    {
        . = ALIGN(16);
        _BssStart = .;
        *(.bss*)
        *(COMMON)
        _BssEnd = .;
    } > RAM

    . = ALIGN(16);
    . += 0x4000;
    _SystemStackTop = .;

    . += 0x1000;
    _SvcStackTop = .;

    . += 0x1000;
    _UndStackTop = .;

    . += 0x1000;
    _AbtStackTop = .;

    . += 0x1000;
    _IrqStackTop = .;

    . += 0x1000;
    _FiqStackTop = .;

    . = ALIGN(16);
    _HeapStart = .;
    _HeapEnd = ORIGIN(RAM) + LENGTH(RAM);

    /DISCARD/ :
    {
        *(.comment*)
        *(.note*)
    }
}
