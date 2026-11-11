[BITS 32]

_kernel_start:
    mov     edx,        0xB8000

    mov     byte [edx],     'O'
    mov     byte [edx+1],   0x0F
    mov     byte [edx+2],   'K'
    mov     byte [edx+3],   0x0F
    mov     byte [edx+4],   '!'
    mov     byte [edx+5],   0x0F



hang:
    jmp     hang

