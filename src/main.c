/*
 * SPDX-License-Identifier: MIT
 *
 * Keyer In The Rye
 * Copyright (c) 2026 Taylor Turner
 */

#include <stdio.h>
#include <stdbool.h>
#include "pico/stdlib.h"

#include "config.h"
#include "keyer.h"
#include "morse.h"
#include "bootsel_button.h"
#include "serial_input.h"

int main(void) {
    stdio_init_all();

    sleep_ms(2000);

    printf("\n================================\n");
    printf(" KEYER IN THE RYE\n");
    printf(" Version: %s\n", FIRMWARE_VERSION);
    printf(" Iambic CW Keyer Starting\n");
    printf("================================\n");
    printf("WPM: %d\n", WPM);
    printf("Unit time: %d ms\n\n", UNIT_MS);

    keyer_init();

    morse_play_message(WELCOME_MESSAGE);

    serial_input_init();

    printf("Press BOOTSEL to replay welcome message.\n\n");

    bool bootsel_was_pressed = false;
    unsigned long last_replay_ms = 0;

    while (true) {
        key_element_t element;

        serial_input_update();

        if (keyer_read_paddles(&element)) {
            keyer_play_element(element);
        } else {
            bool bootsel_now = bootsel_pressed();

            if (bootsel_now && !bootsel_was_pressed) {
                unsigned long now = to_ms_since_boot(get_absolute_time());

                if ((now - last_replay_ms) > 500) {
                    printf("BOOTSEL replay requested\n");
                    morse_play_message(WELCOME_MESSAGE);
                    last_replay_ms = now;
                }
            }

            bootsel_was_pressed = bootsel_now;

            keyer_update_ptt_hang();

            sleep_ms(2);
        }
    }
}