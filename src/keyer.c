/*
 * SPDX-License-Identifier: MIT
 *
 * Keyer In The Rye
 * Copyright (c) 2026 Taylor Turner
 */
 
#include <stdio.h>
#include "pico/stdlib.h"

#include "config.h"
#include "keyer.h"
#include "keyer_hw.h"

static key_element_t last_element = ELEMENT_DAH;

void keyer_init(void) {
    keyer_hw_init();
    keyer_hw_mark_key_time();
}

void keyer_play_element(key_element_t element) {
    int units = element == ELEMENT_DIT ? 1 : 3;

    keyer_hw_key_down();
    sleep_ms(UNIT_MS * units);
    keyer_hw_key_up();

    sleep_ms(UNIT_MS);

    last_element = element;
}

bool keyer_read_paddles(key_element_t *element_out) {
    bool d = keyer_hw_dit_pressed();
    bool a = keyer_hw_dah_pressed();

    if (d && a) {
        printf("SQUEEZE DETECTED\n");

        if (last_element == ELEMENT_DIT) {
            printf("ALTERNATE -> DAH\n");
            *element_out = ELEMENT_DAH;
        } else {
            printf("ALTERNATE -> DIT\n");
            *element_out = ELEMENT_DIT;
        }

        return true;
    }

    if (d) {
        printf("DIT PRESSED\n");
        *element_out = ELEMENT_DIT;
        return true;
    }

    if (a) {
        printf("DAH PRESSED\n");
        *element_out = ELEMENT_DAH;
        return true;
    }

    return false;
}

void keyer_update_ptt_hang(void) {
    unsigned long now = keyer_hw_now_ms();

    if ((now - keyer_hw_last_key_time_ms()) > PTT_HANG_MS) {
        if (keyer_hw_ptt_is_on()) {
            printf("PTT RELEASE\n");
        }

        keyer_hw_ptt_off();
    }
}