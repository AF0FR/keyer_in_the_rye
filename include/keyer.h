#ifndef KEYER_H
#define KEYER_H

#include <stdbool.h>

typedef enum {
    ELEMENT_DIT,
    ELEMENT_DAH
} key_element_t;

void keyer_init(void);
void keyer_play_element(key_element_t element);
bool keyer_read_paddles(key_element_t *element_out);
void keyer_update_ptt_hang(void);

#endif