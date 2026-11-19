[BITS 16]
[org 0x7C00]

start:
    cli

    xor     ax, ax
    mov     ds, ax
    mov     es, ax
    mov     ss, ax
    mov     sp, 0x7000

    mov     [boot_drive], dl

    cld

    ; Collect BIOS E820 memory map
    xor     ebx, ebx
    mov     bp, 0x8000
    mov     word [memory_map_count], 0

memory_get_loop:

    ; Check map buffer capacity (32 entries)
    cmp     word [memory_map_count], 32
    jae     error_map_limit

    ; Prepare E820 request
    mov     eax, 0xE820
    mov     di,  0x5000 ; i hate my life too bro
    mov     ecx, 24
    mov     dword [es:di + 20], 1
    mov     edx, 0x534D4150

    ; Preserve registers that BIOS may modify
    push    ds
    push    es
    push    bp

    sti
    int     0x15

    ; Check BIOS response BEFORE modifying EAX
    jc      error_carry

    cmp     eax, 0x534D4150
    jne     error_signature

    cmp     ecx, 20
    jb      error_length

    cmp     ecx, 24
    ja      error_length

    ; Restore segment registers and destination pointer
    pop     bp
    pop     es
    pop     ds

    ; Copy normalized 24-byte entry
    mov     si, 0x5000 ; i hate my life...
    mov     di, bp
    mov     cx, 24

    cld
    rep     movsb

    add     bp, 24
    inc     word [memory_map_count]

    ; EBX = 0 means enumeration complete
    test    ebx, ebx
    jnz     memory_get_loop

    cli

    ; Load kernel from disk
    xor     ax, ax
    mov     ds, ax
    mov     es, ax

    mov     bx, 0x1000

    mov     ah, 0x02
    mov     al, 0x14
    mov     ch, 0
    mov     cl, 2
    mov     dh, 0
    mov     dl, [boot_drive]

    int     0x13
    jc      disk_error

    cli

    ; Enter protected mode
    lgdt    [gdt_descriptor]

    mov     eax, cr0
    or      eax, 1
    mov     cr0, eax

    jmp     CODE_SEG:init_pm


[BITS 32]

init_pm:
    mov     ax, DATA_SEG
    mov     ds, ax
    mov     es, ax
    mov     fs, ax
    mov     gs, ax
    mov     ss, ax

    mov     esp, 0x90000

    ; Pass E820 information to kernel:
    ; EAX = map address
    ; EBX = number of entries

    mov     eax, 0x8000
    movzx   ebx, word [memory_map_count]

    jmp     0x1000


[BITS 16]

; -------------------------
; Error handlers
; -------------------------

error_carry:
    mov     al, '1'
    jmp     show_memory_error

error_signature:
    mov     al, '2'
    jmp     show_memory_error

error_length:
    mov     al, '3'
    jmp     show_memory_error

error_map_limit:
    mov     al, '4'

show_memory_error:
    mov     ah, 0x0F
    mov     bx, 0xB800
    mov     es, bx
    mov     [es:0], ax
    jmp     $

disk_error:
    mov     ax, 0xB800
    mov     es, ax
    mov     byte [es:0], 'D'
    mov     byte [es:1], 0x0F
    jmp     $


; -------------------------
; GDT
; -------------------------

gdt:
gdt_start:
    dq  0x0000000000000000

gdt_code:
    dw  0xFFFF
    dw  0x0000
    db  0x00
    db  10011010b
    db  11001111b
    db  0x00

gdt_data:
    dw  0xFFFF
    dw  0x0000
    db  0x00
    db  10010010b
    db  11001111b
    db  0x00

gdt_end:

gdt_descriptor:
    dw  gdt_end - gdt_start - 1
    dd  gdt_start

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start


; -------------------------
; Boot data
; -------------------------

boot_drive:
    db  0

memory_map_count:
    dw  0


times 510-($-$$) db 0
dw 0xAA55