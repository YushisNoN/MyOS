global process_start
section .text

process_start:

    mov     ax,     0x10
    mov     ds,     ax
    mov     es,     ax
    mov     fs,     ax
    mov     gs,     ax

    mov     eax,    [esp]
    sti

    call eax

.halt:
    cli
    hlt
    jmp .halt