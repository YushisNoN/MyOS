[BITS 32]
global _start

extern kernel_main
extern __bss_start
extern __bss_end

section .text._start
_start:

    mov     esp,        0x90000
    cld

    ; Clear BSS
    mov     edi,        __bss_start
    mov     ecx,        __bss_end
    sub     ecx,        edi
    xor     eax,        eax
    rep     stosb

    mov byte [0xB8002], 'S'
    mov byte [0xB8003], 0x0F

    call    kernel_main

.hang:
    cli
    hlt
    jmp     .hang