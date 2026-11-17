#include "idt.h"
#include "keyboard.h"
#include "print.h"


struct IDT_ENTRY {
    unsigned short int offset_lowerbits;
    unsigned short int section_selector;
    unsigned char zero;
    unsigned char type_attr;
    unsigned short int offset_higherbits;
};

struct IDT_ENTRY IDT[IDT_SIZE];

void idt_init(void) {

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
    load_idt(idt_ptr);
}

void kb_init(void) {
    unsigned char mask = read_port(0x21);
    mask &= ~(1 << 1);
    write_port(0x21, mask); // Master каскад на IRQ2
    write_port(0xA1, 0x02); // Slave ID

}

void keyboard_handler_main(void) {
    unsigned char status;
    char keycode;

    write_port(0x20, 0x20);

    status = read_port(KEYBOARD_STATUS_PORT);
    if(status & 0x01) {
        keycode = read_port(KEYBOARD_DATA_PORT);
        if(keycode < 0) {
            return;
        }
        putchar(keyboard_map[(unsigned char) keycode]);

    }
    
}
