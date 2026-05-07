#ifndef CONFIG_H
#define CONFIG_H

#include "pico/stdlib.h"

#define FIRMWARE_VERSION "0.1.1"

#define WPM             20
#define TONE_HZ         550
#define PTT_HANG_MS     2000

#define UNIT_MS         (1200 / WPM)

#define DIT_PIN         13
#define DAH_PIN         14
#define PTT_PIN         15
#define TONE_PIN        16
#define CW_KEY_PIN      17
#define LED_PIN         PICO_DEFAULT_LED_PIN

#define TOUCH_INPUTS_ACTIVE_HIGH 1

#define WELCOME_MESSAGE "CQ CQ DE AF0FR"

#endif