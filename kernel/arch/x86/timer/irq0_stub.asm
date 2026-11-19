global irq0_stub
extern pit_irq_handler

section .text
irq0_stub:
    pushad
    push    ds
    push    es
    push    fs
    push    gs

    mov     ax,     0x10          
    mov     es,     ax
    mov     fs,     ax
    mov     gs,     ax

    call    pit_irq_handler

    pop     gs
    pop     fs
    pop     es
    pop     ds
    popad

    iret