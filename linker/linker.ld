ENTRY(_start)
SECTIONS
{
    /* Ядро располагается по этому адрессу */
    . = 0x1000;
    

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
        __bss_start = .;
        *(.bss)
        *(COMMON)
        __bss_end = .;
    }

    . = ALIGN(4096);
    _kernel_end = .;
}