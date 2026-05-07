#ifndef SERIAL_INPUT_H
#define SERIAL_INPUT_H

#include <stddef.h>

#define SERIAL_BUFFER_SIZE 80

void serial_input_init(void);
void serial_input_update(void);

#endif