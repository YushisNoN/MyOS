global process_start
section .text

process_start:
    mov     eax,    [esp]
    call    eax

    cli

.halt:
    hlt
    jmp     .halt