/*
 * SPDX-License-Identifier: MIT
 *
 * Keyer In The Rye
 * Copyright (c) 2026 Taylor Turner
 */

#include "pico/stdlib.h"
#include "hardware/pwm.h"

#include "config.h"
#include "keyer_hw.h"

static uint tone_slice;
static uint tone_channel;
static unsigned long last_key_time = 0;

unsigned long keyer_hw_now_ms(void) {
    return to_ms_since_boot(get_absolute_time());
}

void keyer_hw_mark_key_time(void) {
    last_key_time = keyer_hw_now_ms();
}

unsigned long keyer_hw_last_key_time_ms(void) {
    return last_key_time;
}

void keyer_hw_init(void) {
    gpio_init(DIT_PIN);
    gpio_set_dir(DIT_PIN, GPIO_IN);
    #if !TOUCH_INPUTS_ACTIVE_HIGH
    gpio_pull_up(DIT_PIN);
    #endif

    gpio_init(DAH_PIN);
    gpio_set_dir(DAH_PIN, GPIO_IN);
    #if !TOUCH_INPUTS_ACTIVE_HIGH
    gpio_pull_up(DAH_PIN);
    #endif

    gpio_init(PTT_PIN);
    gpio_set_dir(PTT_PIN, GPIO_OUT);
    gpio_put(PTT_PIN, 0);

    gpio_init(CW_KEY_PIN);
    gpio_set_dir(CW_KEY_PIN, GPIO_OUT);
    gpio_put(CW_KEY_PIN, 0);   

    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);
    gpio_put(LED_PIN, 0);

    gpio_set_function(TONE_PIN, GPIO_FUNC_PWM);

    tone_slice = pwm_gpio_to_slice_num(TONE_PIN);
    tone_channel = pwm_gpio_to_channel(TONE_PIN);

    float clock_divider = 125.0f;
    uint16_t wrap = (uint16_t)((1000000.0f / TONE_HZ) - 1);

    pwm_set_clkdiv(tone_slice, clock_divider);
    pwm_set_wrap(tone_slice, wrap);
    pwm_set_chan_level(tone_slice, tone_channel, 0);
    pwm_set_enabled(tone_slice, true);
}

bool keyer_hw_dit_pressed(void) {
#if TOUCH_INPUTS_ACTIVE_HIGH
    return gpio_get(DIT_PIN) == 1;
#else
    return gpio_get(DIT_PIN) == 0;
#endif
}

bool keyer_hw_dah_pressed(void) {
#if TOUCH_INPUTS_ACTIVE_HIGH
    return gpio_get(DAH_PIN) == 1;
#else
    return gpio_get(DAH_PIN) == 0;
#endif
}

void keyer_hw_key_down(void) {
    uint16_t wrap = pwm_hw->slice[tone_slice].top;
    uint16_t duty = wrap / 2;

    gpio_put(PTT_PIN, 1);
    gpio_put(LED_PIN, 1);
    gpio_put(CW_KEY_PIN, 1);

    pwm_set_chan_level(tone_slice, tone_channel, duty);

    keyer_hw_mark_key_time();
}

void keyer_hw_key_up(void) {
    pwm_set_chan_level(tone_slice, tone_channel, 0);

    gpio_put(LED_PIN, 0);
    gpio_put(CW_KEY_PIN, 0);

    keyer_hw_mark_key_time();
}

void keyer_hw_ptt_off(void) {
    gpio_put(PTT_PIN, 0);
}

bool keyer_hw_ptt_is_on(void) {
    return gpio_get(PTT_PIN);
}