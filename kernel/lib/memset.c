void* memset(void* ptr, int value, unsigned int size) {
    unsigned char* bytes = (unsigned char*)ptr;

    for(unsigned int i = 0; i < size; i++) {
        bytes[i] = (unsigned char)value;
    }

    return ptr;
}