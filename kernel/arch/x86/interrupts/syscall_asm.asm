[BITS 32]

global syscall_stub
extern syscall_handler

section .text

syscall_stub:
    pusha

    xor     eax,    eax
    mov     ax,     ds
    push    eax

    xor     eax,    eax
    mov     ax,     es
    push    eax

    xor     eax,    eax
    mov     ax,     fs
    push    eax

    xor     eax,    eax
    mov     ax,     gs
    push    eax

    mov     ax,     0x10
    mov     ds,     ax
    mov     es,     ax
    mov     fs,     ax
    mov     gs,     ax

    cld

    push    dword   [esp + 32]
    push    dword   [esp + 48]
    call    syscall_handler
    add     esp,    8
    mov     [esp + 44],     eax

    pop     eax
    mov     gs,     ax

    pop     eax
    mov     fs,     ax

    pop     eax
    mov     es,     ax

    pop     eax
    mov     ds,     ax

    popa
    iretd