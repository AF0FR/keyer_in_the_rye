#ifndef KEYER_HW_H
#define KEYER_HW_H

#include <stdbool.h>

void keyer_hw_init(void);

bool keyer_hw_dit_pressed(void);
bool keyer_hw_dah_pressed(void);

void keyer_hw_key_down(void);
void keyer_hw_key_up(void);

void keyer_hw_ptt_off(void);
bool keyer_hw_ptt_is_on(void);

unsigned long keyer_hw_now_ms(void);
void keyer_hw_mark_key_time(void);
unsigned long keyer_hw_last_key_time_ms(void);

#endif