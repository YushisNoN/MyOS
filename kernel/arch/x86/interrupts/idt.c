#include "idt.h"
#include "../../../drivers/keyboard/keyboard.h"
#include "print.h"
#include "shell.h"

extern void page_fault_stub(void);

struct IDT_ENTRY {
    unsigned short int offset_lowerbits;
    unsigned short int section_selector;
    unsigned char zero;
    unsigned char type_attr;
    unsigned short int offset_higherbits;
};

unsigned char keyboard_map[128] =
{
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8',	/* 9 */
   '9', '0', '-', '=', '\b',	/* Backspace */
   '\t',			/* Tab */
   'q', 'w', 'e', 'r',	/* 19 */
   't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',	/* Enter key */
    0,			/* 29   - Control */
   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';',	/* 39 */
   '\'', '`',   0,		/* Left shift */
   '\\', 'z', 'x', 'c', 'v', 'b', 'n',			/* 49 */
   'm', ',', '.', '/',   0,				/* Right shift */
   '*',
    0,	/* Alt */
   ' ',	/* Space bar */
    0,	/* Caps lock */
    0,	/* 59 - F1 key ... > */
    0,   0,   0,   0,   0,   0,   0,   0,
    0,	/* < ... F10 */
    0,	/* 69 - Num lock*/
    0,	/* Scroll Lock */
    0,	/* Home key */
    0,	/* Up Arrow */
    0,	/* Page Up */
   '-',
    0,	/* Left Arrow */
    0,
    0,	/* Right Arrow */
   '+',
    0,	/* 79 - End key*/
    0,	/* Down Arrow */
    0,	/* Page Down */
    0,	/* Insert Key */
    0,	/* Delete Key */
    0,   0,   0,
    0,	/* F11 Key */
    0,	/* F12 Key */
     0,	/* All other keys are undefined */
};

unsigned char shift_keyboard_map[128] = {
    0,  27, '!', '@', '#', '$', '%', '^', '&', '*', /* 9 */
   '(', ')', '_', '+', '\b',    /* Backspace */
   '\t',            /* Tab */
   'Q', 'W', 'E', 'R',  /* 19 */
   'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',    /* Enter key */
    0,          /* 29   - Control */
   'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':',    /* 39 */
   '\"', '~',   0,      /* Left shift */
   '|', 'Z', 'X', 'C', 'V', 'B', 'N',          /* 49 */
   'M', '<', '>', '?',   0,             /* Right shift */
   '*',
    0,  /* Alt */
   ' ', /* Space bar */
    0,  /* Caps lock */
    0,  /* F1 ... */
    0,   0,   0,   0,   0,   0,   0,   0,
    0,  /* F10 */
    0,  /* Num lock */
    0,  /* Scroll Lock */
    0,  /* Home */
    0,  /* Up */
    0,  /* Page Up */
   '_',
    0,  /* Left */
    0,
    0,  /* Right */
   '+',
    0,  /* End */
    0,  /* Down */
    0,  /* Page Down */
    0,  /* Insert */
    0,  /* Delete */
    0,   0,   0,
    0,  /* F11 */
    0,  /* F12 */
    0,
};

struct IDT_ENTRY IDT[IDT_SIZE];


void idt_init(void) {

    // Keyboad init
    unsigned long keyboard_address;
    unsigned long idt_address;
    unsigned long idt_ptr[2];

    keyboard_address = (unsigned long) keyboard_handler;
    IDT[0x21].offset_lowerbits = keyboard_address & 0xFFFF;
    IDT[0x21].section_selector = 0x08;
    IDT[0x21].zero             = 0;
    IDT[0x21].type_attr        = 0x8e;
    IDT[0x21].offset_higherbits= (keyboard_address & 0xFFFF0000) >> 16;


    write_port(0x20 , 0x11);
    write_port(0xA0 , 0x11);

    write_port(0x21 , 0x20);
    write_port(0xA1 , 0x28);

    write_port(0x21 , 0x00);  
    write_port(0xA1 , 0x00);  

    write_port(0x21 , 0x01);
    write_port(0xA1 , 0x01);

    write_port(0x21 , 0xff);
    write_port(0xA1 , 0xff);

    idt_address = (unsigned long)IDT ;
    idt_ptr[0] = (sizeof (struct IDT_ENTRY) * IDT_SIZE) + ((idt_address & 0xFFFF) << 16); 
    idt_ptr[1] = idt_address >> 16;

    // Page fault init

    idt_set_entry(14, (unsigned long)page_fault_stub, 0x08, 0x8E);


    load_idt(idt_ptr);
    
    

    kprintf("IDT init\n");
}

void kb_init(void) {
    unsigned char mask = read_port(0x21);
    mask &= ~(1 << 1); 
    mask &= ~(1 << 2); 
    write_port(0x21, mask); 
    kprintf("Keyboard init\n");
}

static int extended_code = 0;
static int shift_pressed = 0;

void keyboard_handler_main(void) {
    unsigned char status;
    unsigned char scancode;

    status = read_port(KEYBOARD_STATUS_PORT);
    
    if (status & 0x01) {
        scancode = read_port(KEYBOARD_DATA_PORT);

        // Shift button pressed
        if(scancode == 0x2A || scancode == 0x36) {
            shift_pressed = 1;
            write_port(0x20, 0x20);
            return;
        }

        // Shift button release
        if (scancode == 0xAA || scancode == 0xB6) {
            shift_pressed = 0;
            write_port(0x20, 0x20);
            return;
        }

        if (scancode == 0xE0) {
            extended_code = 1;
            write_port(0x20, 0x20);
            return;
        }

        if (scancode & 0x80) {
            extended_code = 0; 
            write_port(0x20, 0x20);
            return;
        }

        if (extended_code) {
            switch (scancode) {
                case 0x48: // Стрелка вверх
                    if(history_nav_offset < history_total) {
                        history_nav_offset++;
                        int target_index = (history_write_idx - history_nav_offset + CMD_HISTORY_SIZE) % CMD_HISTORY_SIZE;
                        clear_line();
                        cp_history_buffer(target_index);

                        cmd_index = kstrlen(cmd_buffer);
                        for(int i = 0; i < cmd_index; ++i) {
                            putchar(cmd_buffer[i]);
                        }
                    }
                    break;
                case 0x50: // Стрелка вниз
                    if(history_nav_offset > 0) {
                        history_nav_offset--;
                        clear_line();
                        if(history_nav_offset == 0) {
                            cmd_index = 0;
                            cmd_buffer[0] = '\0';
                        } else {
                            int target_index = (history_write_idx - history_nav_offset + CMD_HISTORY_SIZE) % CMD_HISTORY_SIZE;
                            cp_history_buffer(target_index);
                            cmd_index = kstrlen(cmd_buffer);
                            for (int i = 0; i < cmd_index; i++) {
                                putchar(cmd_buffer[i]);
                            }
                        }  
                    }
                    break;
                case 0x4B: // Стрелка влево
                    if (cursor_offset > 0) cursor_offset--;
                    break;
                case 0x4D: // Стрелка вправо
                    cursor_offset++;
                    break;
            }
            update_cursor(cursor_offset);
            extended_code = 0;
        } 
        else {
            char ascii = shift_pressed ? shift_keyboard_map[scancode]  : keyboard_map[scancode];
            if (ascii != 0) {
                if(ascii == '\n') {
                    putchar('\n');
                    cmd_buffer[cmd_index] = '\0';
                    execute_command(cmd_buffer);
                    save_history();
                    print_prompt();
                }
                else if(ascii == '\b') {
                    if(cmd_index > 0) {
                        cmd_index--;
                        putchar('\b');
                    }
                }
                else {
                    if(cmd_index < CMD_BUFFER_SIZE - 1) {
                        cmd_buffer[cmd_index++] = ascii;
                        putchar(ascii);
                    }
                }
            }
        }
    }
    write_port(0x20, 0x20);
}

void page_fault_handler(unsigned int error_code) {
    unsigned int fault_address;

    __asm__ volatile("mov %%cr2, %0" : "=r"(fault_address));

    kprintf("\n[PAGE FAULT]\n");
    kprintf("Address: %u\n", fault_address);
    kprintf("Error Code: %u\n", error_code);

    // Present bit
    if (error_code & (1 << 0)) {
        kprintf("Reason: Protection violation\n");
    } else {
        kprintf("Reason: Page not present\n");
    }

    // Read / Write
    if (error_code & (1 << 1)) {
        kprintf("Operation: Write\n");
    } else {
        kprintf("Operation: Read\n");
    }

    // User / Kernel
    if (error_code & (1 << 2)) {
        kprintf("Privilege: User\n");
    } else {
        kprintf("Privilege: Kernel\n");
    }

    if (error_code & (1 << 3)) {
        kprintf("Reserved bit violation\n");
    }

    if (error_code & (1 << 4)) {
        kprintf("Instruction fetch\n");
    }

    for (;;) {
        __asm__ volatile("cli; hlt");
    }
}

void idt_set_entry(unsigned char num, unsigned long base, unsigned short sel, unsigned char flags) {
    IDT[num].offset_lowerbits  = base & 0xFFFF;
    IDT[num].section_selector  = sel;
    IDT[num].zero              = 0;
    IDT[num].type_attr         = flags;
    IDT[num].offset_higherbits = (base & 0xFFFF0000) >> 16;
}