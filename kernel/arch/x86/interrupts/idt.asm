[BITS 32]
extern keyboard_handler_main
global read_port
global write_port
global load_idt
global keyboard_handler

global page_fault_stub
extern page_fault_handler

read_port:
    mov     edx,        [esp + 4]
    in      al,         dx
    ret

write_port:
    mov     edx,        [esp + 4]
    mov     al,         [esp + 4 + 4]
    out     dx,         al
    ret

load_idt:
    mov     edx,        [esp + 4]
    lidt    [edx]
    sti
    ret

keyboard_handler:
    pushad
    call    keyboard_handler_main
    popad
    iretd

page_fault_stub:
    pusha

    push    dword [esp + 32]
    call    page_fault_handler
    add     esp,    4

    popa
    add     esp,    4

    iretd