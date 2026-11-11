OUTPUT_FORMAT("binary")
ENTRY(_start)
SECTIONS
{
    /* Ядро располагается по этому адрессу */
    . = 0x1000

    .text : {
        *(.text._start)
        *(.text)
    }

    .rodata : {
        *(.rodata)
    }

    .data : {
        *(.data)
    }

    .bss : {
        *(.bss)
        *(COMMON)
    }
}