#pragma once
#ifndef ADDRESS_SPACE_H
#define ADDRESS_SPACE_H

typedef struct {
    unsigned int page_directory_physical;
} address_space_t;

int address_space_create(address_space_t* address_space);
void address_space_switch(address_space_t* address_space);

#endif