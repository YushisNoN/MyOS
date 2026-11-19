[BITS 32]
global _start

extern kernel_main
extern __bss_start
extern __bss_end
extern boot_info

section .text._start
_start:

    mov     esp,        0x90000
    cld

    mov     esi,        eax
    mov     edx,        ebx

    mov byte [0xB8000], 'A'
    mov byte [0xB8001], 0x0F

    mov byte [0xB8002], 'B'
    mov byte [0xB8003], 0x0F

    ; Clear BSS
    mov     edi,        __bss_start
    mov     ecx,        __bss_end
    sub     ecx,        edi
    xor     eax,        eax
    rep     stosb

    ; Fill boot_info
    mov     dword [boot_info],      esi
    mov     dword [boot_info + 4],  edx

    mov byte [0xB8004], 'C'
    mov byte [0xB8005], 0x0F

    ; Call kernel_main( &boot_info )
    sub     esp,        12
    push    dword       boot_info
    call    kernel_main
    add     esp,        16

.hang:
    cli
    hlt
    jmp     .hang