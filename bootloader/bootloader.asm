[BITS 16]
[org 0x7C00]

start:
    xor     ax,     ax          ; Clear RAX
    mov     ds,     ax          
    mov     [boot_drive],   dl  ; save original dl

    xor     dx,     dx          ; Clear RCX
    xor     cx,     cx          ; Clear RCX

    mov     es,     ax          ; Clear Extra
    mov     bx,     0x1000      ; Add a offset
    
    mov     ah,     0x02        ; Change mod to read sectors
    mov     al,     0x11        ; Numbers of sectors
    mov     ch,     0x00        ;
    mov     cl,     0x02        ; Sector number
    mov     dh,     0x00        ; Head number
    mov     dl,     [boot_drive]

    int     0x13                ; Interrupt to work with disk

    ; If something do wrong 
    jc      disk_error

    ; Clear Interrupt Flag 
    cli

    ; Selecto our GDT
    lgdt    [gdt_descriptor]

    ;
    mov     eax,    cr0
    or      eax,     1
    mov     cr0,    eax

    ; If all its okey just load kernel
    jmp     CODE_SEG:init_pm

[BITS 32]
init_pm:
    mov     ax,     DATA_SEG
    mov     ds,     ax
    mov     es,     ax
    mov     fs,     ax
    mov     gs,     ax
    mov     ss,     ax

    mov     esp,    0x90000


    mov     eax,    0x1000
    jmp     eax
    

disk_error:
    mov     edx, 0xB8000
    mov     byte [edx],   'E'
    mov     byte [edx+1], 0x0F
    jmp     $

gdt:
    gdt_start:
        dq  0x0

    gdt_code:
        dw  0xFFFF
        dw  0x0
        db  0x0
        db  10011010b
        db  11001111b
        db  0x0

    gdt_data:
        dw  0xFFFF
        dw  0x0
        db  0x0
        db  10010010b
        db  11001111b
        db  0x0
    
    gdt_end:

    gdt_descriptor:
        dw  gdt_end - gdt_start - 1
        dd  gdt_start

CODE_SEG    equ     gdt_code - gdt_start
DATA_SEG    equ     gdt_data - gdt_start

boot_drive:
    db      0

times   510-($-$$) db 0
dw 0xAA55