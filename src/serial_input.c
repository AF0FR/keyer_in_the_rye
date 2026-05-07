/*
 * SPDX-License-Identifier: MIT
 *
 * Keyer In The Rye
 * Copyright (c) 2026 Taylor Turner
 */
 
#include <stdio.h>
#include <stddef.h>
#include "pico/stdlib.h"

#include "serial_input.h"
#include "morse.h"

static char serial_buffer[SERIAL_BUFFER_SIZE];
static size_t serial_index = 0;

void serial_input_init(void) {
    serial_index = 0;

    printf("\nType text and press Enter to send as Morse.\n");
}

void serial_input_update(void) {
    int ch = getchar_timeout_us(0);

    if (ch == PICO_ERROR_TIMEOUT) {
        return;
    }

    if (ch == '\r' || ch == '\n') {
        serial_buffer[serial_index] = '\0';

        printf("\n");

        if (serial_index > 0) {
            printf("SERIAL MORSE: %s\n", serial_buffer);
            morse_play_message(serial_buffer);
        }

        serial_index = 0;
        return;
    }

    if (ch == 8 || ch == 127) {
        if (serial_index > 0) {
            serial_index--;
            printf("\b \b");
        }

        return;
    }

    if (serial_index < SERIAL_BUFFER_SIZE - 1) {
        serial_buffer[serial_index] = (char)ch;
        serial_index++;

        putchar(ch);
    }
}