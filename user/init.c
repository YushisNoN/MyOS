void _start(void) {
    volatile unsigned short* vga = (volatile unsigned short*)0xB8000;

    while(1) {
        vga[10] = 0x0F55;
    }
}